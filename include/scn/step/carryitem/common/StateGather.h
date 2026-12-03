#ifndef SCN_STEP_CARRYITEM_COMMON_STATEGATHER_H
#define SCN_STEP_CARRYITEM_COMMON_STATEGATHER_H

#include "scn/step/carryitem/StateBase.h"

namespace scn {
namespace step {

namespace item {
class Catcher;
}

namespace carryitem {
namespace common {

// TODO: the members and the virtual functions; only the constructor is known so far.
class StateGather : public StateBase {
public:
    StateGather(CarryItem* carryItem, item::Catcher& catcher);
};

}}}}  // namespace scn::step::carryitem::common

#endif
