#define HEL_COMMON_MUTABLEARRAY_ADD_IN_CLASS
#define HEL_COMMON_MUTABLEARRAY_REMOVEATINDEX_IN_CLASS
#define HEL_COMMON_MUTABLEARRAY_DESTRUCTOR_IN_CLASS

#include "scn/step/carryitem/Manager.h"

#include "gobj/Location.h"
#include "hel/common/ExplicitSingleton.h"
#include "hel/common/FixedString.h"
#include "hel/geo/Rect.h"
#include "hel/math/Vector2.h"
#include "hel/math/Vector3.h"
#include "mem/IAllocator.h"
#include "mem/Memory.h"
#include "scn/step/carryitem/CarryItem.h"
#include "scn/step/chara/Lifetime.h"

using hel::common::ExplicitSingleton;
using hel::common::FixedString;
using hel::geo::Rect;
using hel::math::Vector2;

namespace scn {
namespace step {
namespace carryitem {

Manager::Manager(Component& component)
    : mComponent(component)
    , mHeapUnit(FixedString<32>("CarryItemManager"), ExplicitSingleton<mem::Memory>::Object().sceneHeap(), 0x400, 0x10, 4)
    , mHeapExpArray(ExplicitSingleton<mem::Memory>::Object().sceneHeap(), 0x7100, 0x10, "CarryItem")
    , mObjs() {}

Manager::~Manager() {}

util::ObjRefHandle<CarryItem> Manager::request(const Desc& desc) {
    if (mObjs.isFull()) {
        return util::ObjRefHandle<CarryItem>();
    }
    CarryItem* obj = new (mHeapUnit) CarryItem(mComponent, mHeapExpArray, desc);
    mObjs.add(obj);
    return obj->handle();
}

void Manager::clearAllObj() {
    while (mObjs.count() != 0) {
        free(0);
    }
}

util::ObjRefHandle<CarryItem> Manager::chkCollide(const Vector2& pos, u64 uid) {
    for (u32 i = 0; i < mObjs.count(); i++) {
        if (mObjs[i]->chkCollide(pos, uid)) {
            return mObjs[i]->handle();
        }
    }
    return util::ObjRefHandle<CarryItem>();
}

util::ObjRefHandle<CarryItem> Manager::chkCollideSwitch(const Vector2& pos) {
    for (u32 i = 0; i < mObjs.count(); i++) {
        if (mObjs[i]->chkCollideSwitch(pos)) {
            return mObjs[i]->handle();
        }
    }
    return util::ObjRefHandle<CarryItem>();
}

void Manager::procAnim() {
    for (u32 i = 0; i < mObjs.count(); i++) {
        mObjs[i]->procAnim();
    }
}

void Manager::procMove() {
    for (u32 i = 0; i < mObjs.count(); i++) {
        mObjs[i]->procMove();
    }
}

void Manager::procMapColl() {
    for (u32 i = 0; i < mObjs.count(); i++) {
        mObjs[i]->procMapColl();
    }
}

void Manager::procConstraint() {
    for (u32 i = 0; i < mObjs.count(); i++) {
        mObjs[i]->procConstraint();
    }
}

void Manager::procFixPos() {
    for (u32 i = 0; i < mObjs.count(); i++) {
        mObjs[i]->procFixPos();
    }
}

void Manager::procObjCollReact() {
    for (u32 i = 0; i < mObjs.count(); i++) {
        mObjs[i]->procObjCollReact();
    }
}

void Manager::procReadyToRender() {
    for (u32 i = 0; i < mObjs.count(); i++) {
        mObjs[i]->procReadyToRender();
    }
}

void Manager::procDispose() {
    for (u32 i = mObjs.count(); i != 0; i--) {
        u32 index = i - 1;
        if (mObjs[index]->isDead()) {
            free(index);
        }
    }
}

void Manager::updateUseGPU() {
    for (u32 i = 0; i < mObjs.count(); i++) {
        mObjs[i]->updateUseGPU();
    }
}

void Manager::drawDebug() {
    for (u32 i = 0; i < mObjs.count(); i++) {
        mObjs[i]->drawDebug();
    }
}

void Manager::setLifetime(map::BinCarryItemKind kind, u32 lifetime) {
    for (u32 i = 0; i < mObjs.count(); i++) {
        CarryItem* obj = mObjs[i];
        if (kind == obj->kind() && lifetime < obj->lifetime().get()) {
            obj->lifetime().set(lifetime);
        }
    }
}

bool Manager::isExistObj(map::BinCarryItemKind kind, u32 subKind) {
    for (u32 i = 0; i < mObjs.count(); i++) {
        CarryItem* obj = mObjs[i];
        if (kind == obj->kind() && subKind == obj->subKind()) {
            return true;
        }
    }
    return false;
}

bool Manager::chkGatherItem(item::Catcher& catcher, const Rect& rect) {
    for (u32 i = 0; i < mObjs.count(); i++) {
        CarryItem* obj = mObjs[i];
        if (!obj->isDead() && obj->canGather()) {
            Vector2 pos = obj->location().pos().getXY() + Vector2(0.0f, 0.5f);
            if (rect._8 < pos.x && pos.x < rect._C && rect._4 < pos.y && pos.y < rect._0) {
                obj->setIsGathered(true);
                obj->setNextStateGather(catcher);
                return true;
            }
        }
    }
    return false;
}

void Manager::killAllObj() {
    u32 count = mObjs.count();
    for (u32 i = 0; i < count; i++) {
        CarryItem* obj = mObjs[i];
        obj->vanishObjGenerator();
        obj->deadWithEffect();
    }
}

u32 Manager::countExistObjInRect(const Rect& rect) {
    u32 count = 0;
    for (u32 i = 0; i < mObjs.count(); i++) {
        CarryItem* obj = mObjs[i];
        if (!obj->isDead()) {
            Vector2 pos = obj->location().pos().getXY() + Vector2(0.0f, 0.5f);
            if (rect.isInclude(pos.x, pos.y)) {
                count++;
            }
        }
    }
    return count;
}

void Manager::free(u32 index) {
    CarryItem* obj = mObjs[index];
    mObjs.removeAtIndex(index);
    obj->~CarryItem();
    mHeapUnit.free(obj);
}

}}}  // namespace scn::step::carryitem
