#ifndef SCN_STEP_CARRYITEM_USER_H
#define SCN_STEP_CARRYITEM_USER_H

#include "hel/math/Matrix34.h"
#include "hel/math/Vector2.h"
#include "hel/math/Vector3.h"
#include "scn/step/carryitem/CarryItem.h"
#include "types.h"

namespace ocoll {
class Owner;
}

namespace scn {
namespace step {

class Component;

namespace ogen {
class Generator;
}

namespace carryitem {

class User {
public:
    User(Component& component, ::ocoll::Owner& owner);

    bool chkCollide(const hel::math::Vector2& pos);
    void clearTargetItem();
    void useItem(CarryItem& item);
    bool isItemExist() const;
    int targetItemKind() const;
    u32 targetItemSubKind() const;
    int targetItemUseCount() const;
    hel::math::Vector3 targetItemPos() const;
    hel::math::Vector3 targetItemRideOffset() const;
    hel::math::Matrix34 targetItemRideMatrix() const;
    void setIsValid(bool isValid);
    void onStepOver(ogen::Generator* generator);
    void setNextStateSpaceJump();
    void setNextStateDefault();
    void setObjStopSpecial();
    void unsetObjStopSpecial();
    bool isBaloonBombDanger() const;
    void setIsBackDir(bool isBackDir);
    const ::ocoll::Owner& owner() const { return *reinterpret_cast<const ::ocoll::Owner* const*>(this)[1]; }
    // TODO: names; the u32 at 0x48 is what a throw state counts while the button is held.
    void set_48(u32 value) { reinterpret_cast<u32*>(this)[0x48 / 4] = value; }
    void set_4C(u32 value) { reinterpret_cast<u32*>(this)[0x4C / 4] = value; }
    void set_41(bool flag) { reinterpret_cast<bool*>(this)[0x41] = flag; }
    void setIsWalk(bool isWalk) { reinterpret_cast<bool*>(this)[0x42] = isWalk; }
    void setIsRun(bool isRun) { reinterpret_cast<bool*>(this)[0x43] = isRun; }

    bool isRightDir() const { return mIsRightDir; }
    hel::math::Vector3 getOwnerPos() const { return mOwnerPos; }
    ::ocoll::Owner& getOCOwner() { return mOwner; }
    bool isBackDir() const { return mIsBackDir; }
    // TODO: the names of these three are guesses; only their expansions were seen.
    hel::math::Vector3 getConstraintPos() const { return mConstraintPos; }
    bool isNoUseSE() const { return mIsNoUseSE; }
    void clearNoUseSE() { mIsNoUseSE = false; }
    void resetStepShoeInfo();
    // TODO: the name is a guess; only its expansion was seen.
    hel::math::Vector3 getStepShoeScale() const { return _58; }

private:
    Component& mComponent;
    ::ocoll::Owner& mOwner;
    util::ObjRefHandle<CarryItem> mTargetItem;
    bool mIsValid;
    bool mIsItemExist;
    hel::math::Vector3 mConstraintPos;
    hel::math::Vector3 mOwnerPos;
    hel::math::Vector3 _34;
    bool mIsRightDir;
    bool mIsBackDir;
    bool mIsWalk;
    bool mIsRun;
    bool _44;
    u32 _48;
    u32 _4C;
    bool mIsNoUseSE;

public:
    // TODO: what the stomper boot's states read of its user: which script to play, and the model's scale.
    bool _51;
    bool _52;
    bool _53;
    bool _54;
    bool _55;
    hel::math::Vector3 _58;
};

}}}  // namespace scn::step::carryitem

#endif
