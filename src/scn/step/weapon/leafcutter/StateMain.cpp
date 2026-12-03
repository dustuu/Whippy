#include "scn/step/weapon/leafcutter/StateMain.h"

#include "app/Random.h"
#include "g3d/NodeAccessor.h"
#include "g3d/NodeLocalMtxAccessor.h"
#include "gobj/GearModel.h"
#include "gobj/Move.h"
#include "gobj/NodeRepos.h"
#include "gobj/Target.h"
#include "hel/math/Math.h"
#include "hel/math/Matrix34.h"
#include "hel/math/Vector2.h"
#include "hel/math/Vector3.h"
#include "ocoll/Attack.h"
#include "scn/step/chara/Location.h"
#include "scn/step/chara/MapCollResult.h"
#include "scn/step/chara/Model.h"
#include "scn/step/chara/ObjCollLite.h"
#include "scn/step/chara/Water.h"
#include "scn/step/ocoll/HitResistLv.h"
#include "scn/step/weapon/MapColl.h"
#include "scn/step/weapon/Param.h"
#include "scn/step/weapon/Weapon.h"
#include "scn/step/weapon/leafcutter/Param.h"

using hel::math::Math;
using hel::math::Matrix34;
using hel::math::Vector2;
using hel::math::Vector3;

namespace scn {
namespace step {
namespace weapon {
namespace leafcutter {

// The original emits param() after the constructor, so it is defined below its first use.
namespace {

const Param& param(Weapon& weapon);

}

StateMain::StateMain(Weapon* weapon) : StateBase(weapon), _8(), _14(), _20(0.0f), _24(0) {
    obj().objColl().setAttackType(static_cast<ocoll::AttackType>(0x72));
    obj().objColl().addAttack(1, param(obj())._0, Vector2(obj().target().getSign() * param(obj())._4, 0.0f),
                              Vector2(obj().target().getSign() * param(obj())._8, 0.0f));
    obj().move().resetVelocity();
    obj().model().reqScript(0);
    _20 = Math::DegToRad(param(obj())._C * app::Random::RandAF());
}

namespace {

const Param& param(Weapon& weapon) {
    return weapon.param().leafCutter();
}

}

void StateMain::procAnim() {
    if (obj().water().isInWater()) {
        obj().dead();
    }
}

void StateMain::procMove() {
    if (obj().model().isAllEnd()) {
        obj().dead();
        return;
    }
    Vector3 trans = obj().model().model().nodes().at(1).animResultTrans();
    Vector3 cur(trans.z * obj().target().getSign(), trans.y, trans.x);
    _14 = cur - _8;
    _14.rotate(Vector3::BASIS_Z, _20 * obj().target().getSign());
    Vector3 pos = obj().location().pos();
    obj().location().setPos(pos + _14);
    Matrix34 mtx = Matrix34::CreateTrans(Vector3(0.0f, -trans.y, -trans.z));
    obj().model().model().nodes().at(0).localMtx().setRTMtx(mtx);
    _8 = cur;
}

void StateMain::procFixPos() {}

void StateMain::procObjCollReact() {
    if (obj().objColl().attack().isCollide() &&
        obj().objColl().attack().getCollidedHitResistLv() >= ocoll::HIT_RESIST_LV_1) {
        obj().dead();
    }
    if (obj().objColl().attack().isCollideGimmick()) {
        obj().dead();
    }
    if (obj().mapColl().isHit()) {
        if (obj().mapColl().normal().x * obj().target().getSign() < -0.75f) {
            obj().dead();
        }
        if (obj().mapColl().normal().y < 0.0f) {
            _24++;
        } else {
            _24 = 0;
        }
    } else {
        _24 = 0;
    }
    if (_24 == param(obj())._10) {
        obj().dead();
    } else if (obj().mapColl().result().isDead()) {
        obj().dead();
    }
}

}}}}  // namespace scn::step::weapon::leafcutter
