#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace sn {
// Pure state machine. macOS event creation is supplied by the caller, allowing
// press/release behavior to be tested without sending keys to real applications.
class KeyState {
    struct Device {
        uint32_t id=0;
        std::array<int,32> keys;
        std::array<uint64_t,32> modifiers{};
        Device(){keys.fill(-1);}
    };
    std::array<Device,16> devices;
    std::array<unsigned,128> references{};
public:
    template<class Post> void release(uint32_t id,Post post) {
        for(auto& d:devices)if(d.id&&(!id||d.id==id)) {
            for(size_t i=0;i<d.keys.size();++i)if(d.keys[i]>=0) {
                int key=d.keys[i];if(references[key]&&!--references[key])post(key,false,d.modifiers[i]);d.keys[i]=-1;
            }
            d.id=0;
        }
    }
    template<class Post> void update(uint32_t id,uint32_t buttons,const std::array<int,32>& keys,
                                     const std::array<uint64_t,32>& modifiers,Post post) {
        if(!id)return;
        Device* state=nullptr;
        for(auto& d:devices)if(d.id==id){state=&d;break;}
        if(!state)for(auto& d:devices)if(!d.id){d.id=id;state=&d;break;}
        if(!state)return;
        for(size_t i=0;i<32;++i) {
            bool down=buttons&(1u<<i);
            if(down&&state->keys[i]<0&&keys[i]>=0&&keys[i]<128) {
                int key=keys[i];if(!references[key]++)post(key,true,modifiers[i]);
                state->keys[i]=key;state->modifiers[i]=modifiers[i];
            } else if(!down&&state->keys[i]>=0) {
                int key=state->keys[i];if(references[key]&&!--references[key])post(key,false,state->modifiers[i]);
                state->keys[i]=-1;
            }
        }
        if(!buttons)state->id=0;
    }
};
// Buttons assigned a modifier key hold it like the physical key. Presses and
// releases arrive from KeyState, so overlapping buttons and devices count once;
// flags() is the union to carry on flagsChanged and modified input events.
class ModifierState {
    struct Key {int code;uint64_t mask;};
    // NX_*MASK plus the NX_DEVICE* bit that identifies the left or right key.
    static constexpr std::array<Key,8> keys{{{56,0x20002},{60,0x20004},{59,0x40001},{62,0x42000},{58,0x80020},{61,0x80040},{55,0x100008},{54,0x100010}}};
    std::array<bool,8> held{};
public:
    static uint64_t mask(int code){for(const auto& k:keys)if(k.code==code)return k.mask;return 0;}
    void update(int code,bool down){for(size_t i=0;i<keys.size();++i)if(keys[i].code==code)held[i]=down;}
    uint64_t flags() const {uint64_t result=0;for(size_t i=0;i<keys.size();++i)if(held[i])result|=keys[i].mask;return result;}
};
}
