#include "scn/step/chara/HitStop.h"
#include "scn/step/chara/IHitStopCallback.h"

namespace scn {
namespace step {
namespace chara {

HitStop::HitStop()
    : mFrame(0),
      mFrameAfterUpdate(0),
      mWasStopped(false),
      mIsSoft(false),
      mHasArmor(false),
      mCallback(0) {}

HitStop::HitStop(IHitStopCallback& callback)
    : mFrame(0),
      mFrameAfterUpdate(0),
      mWasStopped(false),
      mIsSoft(false),
      mHasArmor(false),
      mCallback(&callback) {}

void HitStop::update() {
    if (mFrame != 0) {
        --mFrame;
    }
    bool stopped = mFrame != 0;
    if (stopped != mWasStopped) {
        mWasStopped = stopped;
        if (mCallback) {
            if (stopped) {
                mCallback->onStart();
            } else {
                mCallback->onEnd();
            }
        }
    }
    mFrameAfterUpdate = mFrame;
}

void HitStop::set(u32 frame) {
    if (mHasArmor) {
        return;
    }
    if (frame == 0) {
        return;
    }
    if (mIsSoft || frame > mFrame) {
        mFrame = frame;
        mIsSoft = false;
    }
}

void HitStop::setSoft(u32 frame) {
    if (mHasArmor) {
        return;
    }
    if (frame == 0) {
        return;
    }
    if (frame > mFrame) {
        mFrame = frame;
        mIsSoft = true;
    }
}

void HitStop::clear() {
    if (mFrame != 0) {
        mFrame = 0;
        mIsSoft = false;
    }
}

void HitStop::setArmor() {
    clear();
    mHasArmor = true;
}

}}}  // namespace scn::step::chara
