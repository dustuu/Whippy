#include "scn/step/carryitem/IndiviUtil.h"

#include "g3d/NodeAccessor.h"
#include "gobj/GearModel.h"
#include "scn/step/carryitem/CarryItem.h"
#include "scn/step/carryitem/abilitystar/ModelDesc.h"
#include "scn/step/carryitem/balloonbomb/ModelDesc.h"
#include "scn/step/carryitem/balloonbomb/Utility.h"
#include "scn/step/carryitem/candle/ModelDesc.h"
#include "scn/step/carryitem/cracker/ModelDesc.h"
#include "scn/step/carryitem/invisiblestone/ModelDesc.h"
#include "scn/step/carryitem/lockkey/ModelDesc.h"
#include "scn/step/carryitem/mtomatobox/ModelDesc.h"
#include "scn/step/carryitem/prismshield/ModelDesc.h"
#include "scn/step/carryitem/repairparts/ModelDesc.h"
#include "scn/step/carryitem/stepshoe/ModelDesc.h"
#include "scn/step/chara/Model.h"

using hel::math::Matrix34;
using hel::math::Vector2;
using hel::math::Vector3;
using mcoll::detail::ShapeDiamondContext;

namespace scn {
namespace step {
namespace carryitem {

chara::ModelDesc& IndiviUtil::ModelDesc(map::BinCarryItemKind kind, u32 variation) {
    switch (kind) {
    case 0:
        return abilitystar::ModelDesc::Create(variation);
    case 1:
        return lockkey::ModelDesc::Create();
    case 2:
        return mtomatobox::ModelDesc::Create();
    case 4:
        return cracker::ModelDesc::Create();
    case 3:
        return candle::ModelDesc::Create();
    case 5:
        return invisiblestone::ModelDesc::Create();
    case 6:
        return balloonbomb::ModelDesc::Create();
    case 7:
        return stepshoe::ModelDesc::Create();
    case 8:
        return prismshield::ModelDesc::Create();
    case 10:
        return repairparts::ModelDesc::Create(variation);
    default:
        return ModelDesc(static_cast<map::BinCarryItemKind>(0), 0);
    }
}

bool IndiviUtil::HasShadow(map::BinCarryItemKind kind) {
    return kind != 5;
}

bool IndiviUtil::HasDarknessLight(map::BinCarryItemKind kind) {
    return kind == 3;
}

bool IndiviUtil::IsEnableDarknessLight(const CarryItem& carryItem) {
    return carryItem.kind() == 3 ? carryItem.useCount() == 0 : false;
}

u32 IndiviUtil::DarknessLightSizeKind(const CarryItem& carryItem) {
    return carryItem.kind() == 3 ? 2 : 8;
}

u32 IndiviUtil::DarknessLightSizeKindUse(const CarryItem& carryItem) {
    return carryItem.kind() == 3 ? 6 : 8;
}

bool IndiviUtil::IsStageItem(map::BinCarryItemKind kind) {
    if (kind == 2 || kind == 4) {
        return true;
    }
    return false;
}

bool IndiviUtil::IsFastReputItem(const CarryItem& carryItem) {
    switch (carryItem.kind()) {
    case 0:
    case 2:
        return false;
    default:
        return true;
    }
}

bool IndiviUtil::IsWalkThroughItem(map::BinCarryItemKind kind) {
    return kind == 0;
}

bool IndiviUtil::IsAirThroughItem(map::BinCarryItemKind kind) {
    return kind != 7;
}

bool IndiviUtil::IsRideItem(map::BinCarryItemKind kind) {
    return kind == 7;
}

Vector3 IndiviUtil::RideOffset(CarryItem& carryItem) {
    if (carryItem.kind() == 7) {
        Vector3 base = carryItem.model().model().nodes().at(0).worldTrans();
        Vector3 top = carryItem.model().model().nodes().at(1).worldTrans();
        return top - base;
    }
    return Vector3::ZERO;
}

Matrix34 IndiviUtil::RideMatrix(CarryItem& carryItem) {
    if (carryItem.kind() == 7) {
        return Matrix34(carryItem.model().model().nodes().at(1).worldRotate(), Vector3::ZERO);
    }
    return Matrix34();
}

f32 IndiviUtil::CollideRadius(map::BinCarryItemKind kind) {
    return 0.95f;
}

u32 IndiviUtil::DeadEffectKind(map::BinCarryItemKind kind) {
    switch (kind) {
    case 7:
        return 0x7A;
    case 8:
        return 0x352;
    default:
        return 0x4B0;
    }
}

bool IndiviUtil::IsReflectOnCollide(map::BinCarryItemKind kind) {
    return kind != 6;
}

bool IndiviUtil::IsDeadOnDamageField(CarryItem& carryItem) {
    switch (carryItem.kind()) {
    case 0:
        return false;
    case 6:
        return !balloonbomb::Utility::IsDanger(carryItem);
    case 7:
        return false;
    default:
        return true;
    }
}

bool IndiviUtil::IsDeadByStrongEnemy(CarryItem& carryItem) {
    switch (carryItem.kind()) {
    case 0:
        return false;
    case 6:
        return !balloonbomb::Utility::IsDanger(carryItem);
    case 7:
        return false;
    case 5:
        return false;
    default:
        return true;
    }
}

bool IndiviUtil::IsUniqueItem(map::BinCarryItemKind kind) {
    return static_cast<u32>(kind - 1) <= 7;
}

f32 IndiviUtil::DefaultScale(CarryItem& carryItem) {
    if (carryItem.kind() == 7) {
        return carryItem.param().stepShoe()._0;
    }
    return 1.0f;
}

Vector2 IndiviUtil::WaterCenterOffset(map::BinCarryItemKind kind) {
    if (kind == 3) {
        return Vector2(0.0f, 0.98f);
    }
    return Vector2(0.0f, 0.5f);
}

ShapeDiamondContext IndiviUtil::MapCollShapeContext(map::BinCarryItemKind kind) {
    if (kind == 0) {
        return ShapeDiamondContext::CreateBaseBottom(0.4f, 0.49f, 0.31f);
    }
    return ShapeDiamondContext::CreateBaseBottom(0.4f, 0.49f, 0.49f);
}

}}}  // namespace scn::step::carryitem
