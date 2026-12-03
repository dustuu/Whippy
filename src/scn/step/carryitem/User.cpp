#define UTIL_OBJREFHANDLE_ASSIGNMENT_IN_CLASS
#define UTIL_OBJLISTNODE_UNLINK_UNCHECKED

#include "scn/step/carryitem/User.h"

#include "gobj/FootState.h"
#include "gobj/Location.h"
#include "metafortress.h"
#include "ocoll/Owner.h"
#include "scn/step/Component.h"
#include "scn/step/carryitem/IndiviUtil.h"
#include "scn/step/carryitem/Manager.h"
#include "scn/step/carryitem/ObjStop.h"
#include "scn/step/carryitem/balloonbomb/Utility.h"
#include "scn/step/chara/Water.h"
#include "util/ObjList.h"

using hel::math::Matrix34;
using hel::math::Vector2;
using hel::math::Vector3;

namespace scn {
namespace step {
namespace carryitem {

// TODO: the original calls isItemExist, useItem, clearTargetItem and targetItemKind where this unit expands them;
// why it does not is not known (#pragma dont_inline also stops the handle's operator->, which the original
// expands). The ObjRefHandle destructor passes -1 to the ObjListNode destructor in the original, 0 here.

User::User(Component& component, ::ocoll::Owner& owner)
    : mComponent(component)
    , mOwner(owner)
    , mTargetItem()
    , mIsValid(true)
    , mIsItemExist(false)
    , mConstraintPos()
    , mOwnerPos()
    , _34()
    , mIsRightDir(true)
    , mIsBackDir(false)
    , mIsWalk(false)
    , mIsRun(false)
    , _44(false)
    , _48(0)
    , _4C(0)
    , mIsNoUseSE(false)
    , _51(false)
    , _52(false)
    , _53(false)
    , _54(false)
    , _55(false)
    , _58(Vector3::ALL_ONE) {}

bool User::chkCollide(const Vector2& pos) {
    if (!mIsValid) {
        return false;
    }
    if (isItemExist()) {
        return false;
    }
    util::ObjRefHandle<CarryItem> item = mComponent.carryItemManager().chkCollide(pos, mOwner.rootUid());
    if (item.isNull()) {
        return false;
    }
    if (!item->isEnableCarry()) {
        if (!item->isGathering() || item->getGatherOwnerUid() != mOwner.rootUid()) {
            return false;
        }
    }
    if (mIsWalk && item->isWalkThroughItem()) {
        return false;
    }
    if (mIsRun && item->isRunThroughItem()) {
        return false;
    }
    if (_44) {
        bool isInWater = item->water().isInWater();
        if ((isInWater && item->footState().isAir()) || (!isInWater && item->isAirThroughItem())) {
            return false;
        }
    }
    useItem(*item.operator->());
    return true;
}

void User::clearTargetItem() {
    if (isItemExist()) {
        mTargetItem->clearUser();
        mTargetItem->setReleaseType(static_cast<ReleaseType>(_4C));
        mTargetItem->setThrowPower(_48);
        mTargetItem->setCollideInterval(30);
        mTargetItem = util::ObjRefHandle<CarryItem>();
        mIsItemExist = false;
    }
}

void User::useItem(CarryItem& item) {
    if (!isItemExist()) {
        mIsItemExist = true;
        mTargetItem = item.handle();
        mTargetItem->setUser(*this);
    }
}

bool User::isItemExist() const {
    return mIsItemExist;
}

int User::targetItemKind() const {
    return mTargetItem->kind();
}

u32 User::targetItemSubKind() const {
    return mTargetItem->subKind();
}

int User::targetItemUseCount() const {
    return mTargetItem->useCount();
}

Vector3 User::targetItemPos() const {
    return mTargetItem->location().pos();
}

Vector3 User::targetItemRideOffset() const {
    return IndiviUtil::RideOffset(*mTargetItem.operator->());
}

Matrix34 User::targetItemRideMatrix() const {
    return IndiviUtil::RideMatrix(*mTargetItem.operator->());
}

void User::setIsValid(bool isValid) {
    if (mIsValid != isValid) {
        if (!isValid && isItemExist()) {
            _48 = 0;
            clearTargetItem();
        }
        mIsValid = isValid;
    }
}

void User::onStepOver(ogen::Generator* generator) {
    if (isItemExist()) {
        if (generator != 0) {
            mTargetItem->setObjGenerator(*generator);
        }
        mTargetItem->onStepOver();
    }
}

void User::setNextStateSpaceJump() {
    if (isItemExist()) {
        mTargetItem->setNextStateSpaceJump();
    }
}

void User::setNextStateDefault() {
    if (isItemExist()) {
        mTargetItem->setNextStateDefaultExt();
    }
}

#define MF_FUNCTION setObjStopSpecial__Q43scn4step9carryitem4UserFv
void User::setObjStopSpecial() {
    volatile u32 start;
    volatile u32 end;
    volatile u32 expected;
    u32 i;
    u32 base;
    u32 limit;
    u32 hash;

    asm {
        bl      after1
        opword  MF_WORD(0x24)
        opword  0x22E68CE5
    after1:
        mflr    r15
        lwz     r26, 0x0(r15)
        stw     r26, expected
        bl      after2
        opword  0x3B10DC02
        opword  0x14B00B80
        opword  MF_WORD(0x44)
        opword  MF_WORD(0x48)
        opword  0x101B2F93
        opword  0x6852A580
    after2:
        mflr    r15
        lwz     r24, 0xc(r15)
        lwz     r30, 0x8(r15)
        add     r24, r30, r24
        stw     r24, end
        stw     r30, start
    }
    base = start;
    limit = end - base + 1;
    hash = 0xBF;
    i = -1;
    for (;;) {
        i += 2;
        if (i == limit) {
            break;
        }
        hash = ((hash << 4) ^ (hash >> 28)) ^ *(u16*)(base + i - 1);
    }
    hash += hash << 13;
    hash ^= hash >> 7;
    hash += hash << 3;
    hash ^= hash >> 17;
    hash += hash << 5;
    hash ^= expected;
    if (hash != 0) {
        volatile u32 offset;
        volatile u32 response;
        volatile u32 base2;
        volatile u32 key;

        asm {
            bl      after3
            opword  0x00F1D980
            opword  0x28929F80
            opword  0xBC889990
            opword  MF_WORD(0xF4)
        after3:
            mflr    r15
            lwz     r19, 0xc(r15)
            stw     r19, -0x4(r1)
            stw     r15, 0x0(r1)
            stw     r19, -0x4(r1)
            stw     r15, -0x8(r1)
            mtlr    r19
            bl      after4
            opword  MF_WORD(0x118)
            opword  0x0CC8FF93
            opword  0x44CD1490
            opword  MF_WORD(0x124)
        after4:
            mflr    r30
            lwz     r28, 0xc(r30)
            stw     r28, key
            lwz     r28, 0x0(r30)
            stw     r30, base2
            stw     r28, offset
        }
        response = offset ^ key;
        response = response + base2;
        asm {
            lwz     r29, response
            mtlr    r29
            blr
        }
    } else if (isItemExist()) {
        mTargetItem->objStop().setSpecial();
    }
}
#undef MF_FUNCTION

void User::unsetObjStopSpecial() {
    if (isItemExist()) {
        mTargetItem->objStop().unsetSpecial();
    }
}

bool User::isBaloonBombDanger() const {
    if (isItemExist() && targetItemKind() == 6) {
        return balloonbomb::Utility::IsDanger(*mTargetItem.operator->());
    }
    return false;
}

void User::resetStepShoeInfo() {
    _51 = false;
    _52 = false;
    _53 = false;
    _54 = false;
    _55 = false;
    _58 = Vector3::ALL_ONE;
}

}}}  // namespace scn::step::carryitem
