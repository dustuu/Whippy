#ifndef SCN_STEP_BOSS_COMMANDER_H
#define SCN_STEP_BOSS_COMMANDER_H

#include "hel/common/MutableArray.h"
#include "hel/geo/Rect.h"
#include "hel/math/Vector2.h"
#include "scn/step/boss/Desc.h"
#include "util/ObjRefHandle.h"

namespace scn {
namespace step {

class Component;

namespace boss {

class Boss;

class Commander {
public:
    hel::geo::Rect getBootRect() const;
    u32 getLowperCount() const;

private:
    Component& mComponent;
    hel::common::MutableArray<Desc, 4> mDescs;
    hel::common::MutableArray<util::ObjRefHandle<Boss>, 4> mBosses;
    hel::math::Vector2 mBootCenter;
    hel::math::Vector2 _F4;
    f32 _FC;
    u32 _100;
    u32 _104;
    u32 _108;
    u32 _10C;
    u32 _110;
    u32 mBlockBootKind;
    u32 _118;
};

}}}  // namespace scn::step::boss

#endif
