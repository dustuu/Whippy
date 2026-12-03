#ifndef SCN_STEP_CHARA_HITSTOP_H
#define SCN_STEP_CHARA_HITSTOP_H

#include "types.h"

namespace scn {
namespace step {
namespace chara {

class IHitStopCallback;

class HitStop {
public:
    HitStop();
    HitStop(IHitStopCallback& callback);

    void update();
    bool isStopped() const;
    void clear();
    void set(u32 frame);
    void setSoft(u32 frame);
    void setArmor();
    void unsetArmor();
    u32 get() const;

private:
    u32 mFrame;
    u32 mFrameAfterUpdate;
    bool mWasStopped;
    bool mIsSoft;
    bool mHasArmor;
    IHitStopCallback* mCallback;
};

}}}  // namespace scn::step::chara

#endif
