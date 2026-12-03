#include "scn/step/weapon/leafcutter2/StateMain.h"

#include "gobj/Move.h"
#include "gobj/MoveParam.h"
#include "hel/math/Direction3.h"
#include "hel/math/Matrix34.h"
#include "hel/math/Vector3.h"
#include "ocoll/Attack.h"
#include "scn/step/chara/Model.h"
#include "scn/step/chara/ModelRotCtrl.h"
#include "scn/step/chara/ObjCollLite.h"
#include "scn/step/chara/Water.h"
#include "scn/step/ocoll/HitResistLv.h"
#include "scn/step/weapon/MapColl.h"
#include "scn/step/weapon/Param.h"
#include "scn/step/weapon/Weapon.h"
#include "scn/step/weapon/leafcutter2/Param.h"

using hel::math::Direction3;
using hel::math::Matrix34;
using hel::math::Vector3;

namespace scn {
namespace step {
namespace weapon {
namespace leafcutter2 {

StateMain::StateMain(Weapon* weapon) : StateBase(weapon) {
    obj().objColl().setAttackType(static_cast<ocoll::AttackType>(0x78));
    obj().objColl().addAttack(0, obj().param().leafCutter2()._0);
    obj().model().rotCtrl().initRotH(0.0f);
    Direction3 dir;
    dir.mFront = obj().move().velocity();
    dir.mFront.normalize();
    dir.mUp = Vector3::BASIS_Z;
    dir.restructFrontUp();
    obj().model().setCustomMtx(Matrix34(dir, Vector3::ZERO));
}

void StateMain::procAnim() {
    if (obj().water().isInWater()) {
        obj().dead();
    }
}

void StateMain::procMove() {
    const gobj::MoveParamDecel& decel = gobj::MoveParamDecel::Zero();
    const gobj::MoveParamFall& fall = gobj::MoveParamFall::Zero();
    obj().move().airDecelFall(decel, fall);
}

void StateMain::procFixPos() {
    if (obj().objColl().attack().isCollide() &&
        obj().objColl().attack().getCollidedHitResistLv() >= ocoll::HIT_RESIST_LV_1) {
        obj().dead();
    }
    if (obj().objColl().attack().isCollideGimmick()) {
        obj().dead();
    }
    if (obj().mapColl().isHit()) {
        obj().dead();
    }
}

void StateMain::procObjCollReact() {}

}}}}  // namespace scn::step::weapon::leafcutter2
