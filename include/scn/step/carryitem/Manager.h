#ifndef SCN_STEP_CARRYITEM_MANAGER_H
#define SCN_STEP_CARRYITEM_MANAGER_H

#include "hel/common/MutableArray.h"
#include "mem/HeapExpArray.h"
#include "mem/HeapUnit.h"
#include "scn/step/map/BinCarryItemKind.h"
#include "types.h"
#include "util/ObjRefHandle.h"

namespace hel {
namespace geo {
class Rect;
}
namespace math {
class Vector2;
}}  // namespace hel::math

namespace scn {
namespace step {

class Component;

namespace item {
class Catcher;
}

namespace carryitem {

class CarryItem;
class Desc;

class Manager {
public:
    Manager(Component& component);
    ~Manager();

    util::ObjRefHandle<CarryItem> request(const Desc& desc);
    void clearAllObj();
    util::ObjRefHandle<CarryItem> chkCollide(const hel::math::Vector2& pos, u64 uid);
    util::ObjRefHandle<CarryItem> chkCollideSwitch(const hel::math::Vector2& pos);
    void procAnim();
    void procMove();
    void procMapColl();
    void procConstraint();
    void procFixPos();
    void procObjCollReact();
    void procReadyToRender();
    void procDispose();
    void updateUseGPU();
    void drawDebug();
    void setLifetime(map::BinCarryItemKind kind, u32 lifetime);
    bool isExistObj(map::BinCarryItemKind kind, u32 subKind);
    bool chkGatherItem(item::Catcher& catcher, const hel::geo::Rect& rect);
    void killAllObj();
    u32 countExistObjInRect(const hel::geo::Rect& rect);

private:
    void free(u32 index);

    Component& mComponent;
    mem::HeapUnit mHeapUnit;
    mem::HeapExpArray mHeapExpArray;
    hel::common::MutableArray<CarryItem*, 16> mObjs;
};

}}}  // namespace scn::step::carryitem

#endif
