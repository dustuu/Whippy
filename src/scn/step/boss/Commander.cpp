#include "scn/step/boss/Commander.h"

#include "scn/step/boss/Utility.h"

namespace scn {
namespace step {
namespace boss {

hel::geo::Rect Commander::getBootRect() const {
    hel::geo::Rect rect;
    if (Utility::IsArena(mComponent)) {
        const hel::geo::Rect arena(20.0f, -5.0f, -20.0f, 20.0f);
        rect._0 = arena._0;
        rect._4 = arena._4;
        rect._8 = arena._8;
        rect._C = arena._C;
    } else if (getLowperCount() != 0) {
        switch (mBlockBootKind) {
        case 0:
            rect.set(15.0f, -5.0f, -6.0f, 6.0f);
            break;
        case 1:
            rect.set(7.2f, -2.0f, -20.0f, 20.0f);
            break;
        }
    } else {
        rect.set(15.0f, -5.0f, -2.0f, 2.0f);
    }
    rect.trans(mBootCenter.x, mBootCenter.y);
    return rect;
}

}}}  // namespace scn::step::boss
