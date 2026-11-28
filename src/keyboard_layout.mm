// Kept apart from service.mm so Carbon's global names stay out of it.
#import <AppKit/AppKit.h>
#import <Carbon/Carbon.h>
#include "keyboard_layout.hpp"

namespace sn {
namespace {
// Only the main typing block (key codes 0-0x32) is searched, so keypad keys
// are never chosen. Unshifted keys are preferred: menus match Cmd+(zoom in)
// to an unshifted + key where the layout has one, and to Cmd+= otherwise.
bool currentZoomKeys(ZoomKeys& keys) {
    TISInputSourceRef source=TISCopyCurrentKeyboardLayoutInputSource(); // main thread only
    if(!source)return false;
    CFDataRef data=(CFDataRef)TISGetInputSourceProperty(source,kTISPropertyUnicodeKeyLayoutData);
    auto layout=data?reinterpret_cast<const UCKeyboardLayout*>(CFDataGetBytePtr(data)):nullptr;
    auto find=[&](UniChar target,bool shift)->int{
        for(UInt16 code=0;code<=0x32;++code){
            UInt32 dead=0;UniChar chars[4];UniCharCount length=0;
            if(UCKeyTranslate(layout,code,kUCKeyActionDown,shift?(shiftKey>>8)&0xff:0,LMGetKbdType(),
                kUCKeyTranslateNoDeadKeysMask,&dead,4,&length,chars)==noErr&&length==1&&chars[0]==target)return code;
        }
        return -1;
    };
    bool found=false;
    if(layout){
        ZoomKeys next;
        next.in=find('+',false);
        if(next.in<0)next.in=find('=',false);
        if(next.in<0){next.in=find('+',true);next.inShift=true;}
        next.out=find('-',false);
        if(next.out<0){next.out=find('-',true);next.outShift=true;}
        if(next.in>=0&&next.out>=0){keys=next;found=true;}
    }
    CFRelease(source);
    return found;
}
}
void watchZoomKeys(void (*update)(ZoomKeys)) {
    auto refresh=^{ZoomKeys keys;if(currentZoomKeys(keys))update(keys);};
    refresh();
    static id observer=[NSDistributedNotificationCenter.defaultCenter
        addObserverForName:(__bridge NSString*)kTISNotifySelectedKeyboardInputSourceChanged
        object:nil queue:NSOperationQueue.mainQueue usingBlock:^(NSNotification*){refresh();}];
    (void)observer;
}
}
