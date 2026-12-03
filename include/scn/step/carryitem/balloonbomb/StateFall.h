#ifndef SCN_STEP_CARRYITEM_BALLOONBOMB_STATEFALL_H
#define SCN_STEP_CARRYITEM_BALLOONBOMB_STATEFALL_H

#include "scn/step/carryitem/StateBase.h"

namespace scn {
namespace step {
namespace carryitem {
namespace balloonbomb {

// TODO: the members and the virtual functions; only the constructor is known so far.
class StateFall : public StateBase {
public:
    StateFall(CarryItem* carryItem, bool, bool);
};

}}}}  // namespace scn::step::carryitem::balloonbomb

#endif
