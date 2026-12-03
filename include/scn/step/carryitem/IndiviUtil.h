#ifndef SCN_STEP_CARRYITEM_INDIVIUTIL_H
#define SCN_STEP_CARRYITEM_INDIVIUTIL_H

#include "hel/math/Matrix34.h"
#include "hel/math/Vector2.h"
#include "hel/math/Vector3.h"
#include "mcoll/detail/ShapeDiamondContext.h"
#include "scn/step/map/BinCarryItemKind.h"
#include "types.h"

namespace scn {
namespace step {

namespace chara {
class ModelDesc;
}

namespace carryitem {

class CarryItem;

class IndiviUtil {
public:
    static chara::ModelDesc& ModelDesc(map::BinCarryItemKind kind, u32 variation);
    static bool HasShadow(map::BinCarryItemKind kind);
    static bool HasDarknessLight(map::BinCarryItemKind kind);
    static bool IsEnableDarknessLight(const CarryItem& carryItem);
    static u32 DarknessLightSizeKind(const CarryItem& carryItem);
    static u32 DarknessLightSizeKindUse(const CarryItem& carryItem);
    static bool IsStageItem(map::BinCarryItemKind kind);
    static bool IsFastReputItem(const CarryItem& carryItem);
    static bool IsWalkThroughItem(map::BinCarryItemKind kind);
    static bool IsAirThroughItem(map::BinCarryItemKind kind);
    static bool IsRideItem(map::BinCarryItemKind kind);
    static hel::math::Vector3 RideOffset(CarryItem& carryItem);
    static hel::math::Matrix34 RideMatrix(CarryItem& carryItem);
    static f32 CollideRadius(map::BinCarryItemKind kind);
    static u32 DeadEffectKind(map::BinCarryItemKind kind);
    static bool IsReflectOnCollide(map::BinCarryItemKind kind);
    static bool IsDeadOnDamageField(CarryItem& carryItem);
    static bool IsDeadByStrongEnemy(CarryItem& carryItem);
    static bool IsUniqueItem(map::BinCarryItemKind kind);
    static f32 DefaultScale(CarryItem& carryItem);
    static hel::math::Vector2 WaterCenterOffset(map::BinCarryItemKind kind);
    static mcoll::detail::ShapeDiamondContext MapCollShapeContext(map::BinCarryItemKind kind);
};

}}}  // namespace scn::step::carryitem

#endif
