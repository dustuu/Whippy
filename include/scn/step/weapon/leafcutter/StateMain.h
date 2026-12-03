#ifndef SCN_STEP_WEAPON_LEAFCUTTER_STATEMAIN_H
#define SCN_STEP_WEAPON_LEAFCUTTER_STATEMAIN_H

#include "hel/math/Vector3.h"
#include "scn/step/weapon/StateBase.h"
#include "types.h"

namespace scn {
namespace step {
namespace weapon {
namespace leafcutter {

class StateMain : public StateBase {
public:
    StateMain(Weapon* weapon);
    virtual void procAnim();
    virtual void procMove();
    virtual void procFixPos();
    virtual void procObjCollReact();

private:
    hel::math::Vector3 _8;
    hel::math::Vector3 _14;
    f32 _20;
    u32 _24;
};

}}}}  // namespace scn::step::weapon::leafcutter

#endif
