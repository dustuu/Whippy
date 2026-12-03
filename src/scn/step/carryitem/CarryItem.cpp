#define MEM_EXPLICITSCOPEDPTR_DESTRUCT_INLINE

#include "scn/step/carryitem/CarryItem.h"

#include "g3d/ModelAccessor.h"
#include "g3d/NodeAccessor.h"
#include "g3d/ModelAnimAccessor.h"
#include "gobj/Anim.h"
#include "gobj/Model.h"
#include "scn/step/hero/AbilityKindUtil.h"
#include "gobj/FootState.h"
#include "hel/geo/Rect.h"
#include "scn/step/camera/MainCamera.h"
#include "scn/step/core/PermSoundSE.h"
#include "scn/step/core/PermEffect.h"
#include "scn/step/arena/Manager.h"
#include "scn/arena/ArenaData.h"
#include "scn/step/map/KindUtil.h"
#include "scn/step/Context.h"
#include "scn/step/StorageAccessor.h"
#include "hel/math/Math.h"
#include "scn/step/carryitem/StateBase.h"
#include "scn/step/sfx/DarknessRoot.h"
#include "scn/step/DebugStepSettingProxy.h"
#include "gobj/Location.h"
#include "gobj/Move.h"
#include "gobj/Target.h"
#include "metafortress.h"
#include "scn/step/Component.h"
#include "scn/step/carryitem/Desc.h"
#include "scn/step/carryitem/Flash.h"
#include "scn/step/carryitem/IndiviUtil.h"
#include "scn/step/carryitem/Manager.h"
#include "scn/step/carryitem/MapColl.h"
#include "scn/step/carryitem/ObjStop.h"
#include "scn/step/carryitem/ScriptCallback.h"
#include "scn/step/carryitem/StateCallback.h"
#include "scn/step/carryitem/User.h"
#include "scn/step/carryitem/VacuumReceiver.h"
#include "scn/step/carryitem/abilitystar/StateBound.h"
#include "scn/step/carryitem/balloonbomb/StateFall.h"
#include "scn/step/carryitem/candle/StateFall.h"
#include "scn/step/carryitem/common/StateGather.h"
#include "scn/step/carryitem/common/StateSpaceJump.h"
#include "scn/step/carryitem/common/StateWaitReput.h"
#include "scn/step/carryitem/cracker/StateFall.h"
#include "scn/step/carryitem/invisiblestone/StateFall.h"
#include "scn/step/carryitem/lockkey/StateFall.h"
#include "scn/step/carryitem/mtomatobox/StateFall.h"
#include "scn/step/carryitem/prismshield/StateFall.h"
#include "scn/step/carryitem/repairparts/StateUse.h"
#include "scn/step/carryitem/stepshoe/StateFall.h"
#include "scn/step/chara/Effect.h"
#include "scn/step/chara/GroundChecker.h"
#include "scn/step/chara/LandConstraint.h"
#include "scn/step/chara/Lifetime.h"
#include "scn/step/chara/Model.h"
#include "scn/step/chara/ModelRotCtrl.h"
#include "scn/step/chara/ObjCollLite.h"
#include "scn/step/chara/Shadow.h"
#include "scn/step/chara/Shake.h"
#include "scn/step/chara/SoundSE.h"
#include "scn/step/chara/Water.h"
#include "scn/step/chara/WorldCage.h"
#include "scn/step/ogen/Generator.h"
#include "scn/step/sfx/DarknessLight.h"
#include "std/tr1/reference_wrapper.h"

using hel::math::Vector2;
using hel::math::Vector3;

namespace scn {
namespace step {
namespace carryitem {

#define MF_FUNCTION __dt__Q43scn4step9carryitem9CarryItemFv
CarryItem::~CarryItem() {
    volatile u32 start;
    volatile u32 end;
    volatile u32 expected;
    u32 i;
    u32 base;
    u32 hash;
    u32 limit;

    asm {
        bl      after1
        opword  MF_WORD(0x30)
        opword  0xACEF0B91
        opword  MF_WORD(0x38)
    after1:
        mflr    r18
        lwz     r28, 0x0(r18)
        add     r28, r28, r18
        stw     r28, start
        lwz     r22, 0x8(r18)
        add     r28, r28, r22
        stw     r28, end
    }
    mStateChanger->reset();
    hash = 0x811C9DC5;
    i = 1;
    base = start;
    limit = end - base + 1;
    mVacuumReceiver->setIsValid(false);
    for (; i != limit; i += 2) {
        hash ^= *(u16*)(base + i - 1);
        hash *= 0x01000181;
    }
    asm {
        bl      after2
        opword  MF_WORD(0xBC)
        opword  0x988E62E7
    after2:
        mflr    r22
        lwz     r30, 0x0(r22)
        stw     r30, expected
    }
    if (hash - expected == 0 && hasObjGenerator()) {
        mObjGenerator->decCount();
        mObjGenerator = 0;
    }
    mHandleOwner.unset();
}
#undef MF_FUNCTION

util::ObjRefHandle<CarryItem> CarryItem::handle() {
    return mHandleOwner.handle();
}

void CarryItem::procAnim() {
    if (mIsDead || mObjStop->isStopped()) {
        return;
    }
    if (!mUser.wasSet()) {
        mLifetime->update();
    }
    if (mLifetime->isDead()) {
        deadWithEffect();
        return;
    }
    mModel->procAnim();
    mWater->update();
    mModel->shake().update();
    f32 max;
    f32 radius = _50 + 0.01f * IndiviUtil::CollideRadius(mKind);
    max = IndiviUtil::CollideRadius(mKind);
    _50 = hel::math::Math::Min(radius, max);
    mStateChanger->changeStateIfPossible();
    static_cast<StateBase&>(mStateChanger->currentState()).procAnim();
    mStateChanger->changeStateIfPossible();
    if (mDarknessLight.isConstruct()) {
        mDarknessLight->updateFrame();
    }
}

void CarryItem::procMove() {
    if (mIsDead || mObjStop->isStopped()) {
        return;
    }
    mLocation->updatePrevPos();
    mStateChanger->changeStateIfPossible();
    static_cast<StateBase&>(mStateChanger->currentState()).procMove();
    mStateChanger->changeStateIfPossible();
}

void CarryItem::procMapColl() {
    if (mIsDead || mObjStop->isStopped()) {
        return;
    }
    mLandConstraint->update(mMapColl->result());
    mWorldCage->proc();
    if (mWorldCage->isTooFar()) {
        deadWithEffect();
        return;
    }
    mMapColl->procMapColl();
}

void CarryItem::procConstraint() {
    if (mIsDead || mObjStop->isStopped()) {
        return;
    }
    mStateChanger->changeStateIfPossible();
    static_cast<StateBase&>(mStateChanger->currentState()).procConstraint();
    mStateChanger->changeStateIfPossible();
}

void CarryItem::procObjCollReact() {
    if (mIsDead || mObjStop->isStopped()) {
        return;
    }
    mStateChanger->changeStateIfPossible();
    static_cast<StateBase&>(mStateChanger->currentState()).procObjCollReact();
    mStateChanger->changeStateIfPossible();
    if (mShadow.isConstruct()) {
        mShadow->update();
    }
}

void CarryItem::procReadyToRender() {
    if (mIsDead) {
        return;
    }
    mFlash->update();
    mModel->procReadyToRender();
    if (mDarknessLight.isConstruct() && IndiviUtil::IsEnableDarknessLight(*this) && canShowDarknessLight()) {
        mComponent.darknessRoot().lightsAdd(*mDarknessLight.operator->());
    }
}

void CarryItem::updateUseGPU() {
    mFlash->updateUseGPU();
    if (mShadow.isConstruct()) {
        mShadow->updateUseGPU();
    }
}

// TODO: the original asks one of DebugStepSettingProxy's settings, which the link folded together; which one
// is not known.
void CarryItem::drawDebug() {
    if (!mIsDead && DebugStepSettingProxy::GetDebugDrawSettingMapCollActor()) {
        mapColl().drawDebug();
    }
}

void CarryItem::dead() {
    if (mIsDead) {
        return;
    }
    if (mKind == 1) {
        mEffect->releaseAndVanish();
        mEffectBack->releaseAndVanish();
        mEffectWarp->releaseAndVanish();
    }
    deadProc();
    if (!isDisableReputItem() && isFastReputItem() && mObjGenerator != 0) {
        reset();
        mStateChanger->setNextState<common::StateWaitReput, CarryItem*>(this);
        mStateChanger->changeStateIfPossible();
    } else {
        vanishObjGenerator();
    }
    if (mKind == 2 && mComponent.arenaManager().isArena() && map::KindUtil::IsArenaStage(mComponent.context().mapKind)) {
        mComponent.arenaManager().setBoxState(static_cast<scn::arena::ArenaData::BoxState>(1));
    }
}

void CarryItem::deadWithEffect() {
    if (mIsDead) {
        return;
    }
    mEffect->releaseAndVanish();
    mEffectWarp->releaseAndVanish();
    mComponent.permEffect().normal().requestP(static_cast<effect::Kind>(IndiviUtil::DeadEffectKind(mKind)), centerPos());
    Vector3 pos = location().pos();
    hel::geo::Rect rect = mComponent.mainCamera().getViewRect();
    bool isInView = true;
    if (pos.x < rect._8 - 2.0f) {
        isInView = false;
    }
    if (pos.x > 2.0f + rect._C) {
        isInView = false;
    }
    if (pos.y < rect._4 - 2.0f) {
        isInView = false;
    }
    if (pos.y > 2.0f + rect._0) {
        isInView = false;
    }
    if (isInView) {
        mComponent.permSoundSE().start(0x100);
    }
    dead();
}

void CarryItem::setObjGenerator(ogen::Generator& generator) {
    mObjGenerator = &generator;
    generator.incCount();
}

void CarryItem::vanishObjGenerator() {
    if (mObjGenerator != 0) {
        mObjGenerator->reqDead();
        mObjGenerator = 0;
    }
}

void CarryItem::setUser(User& user) {
    mUser.set(user);
    _48 = user.getOCOwner().rootUid();
}

void CarryItem::clearUser() {
    mUser.reset();
    _50 = 0.0f;
}

hel::common::PointerWrapper<User> CarryItem::getUser() {
    return mUser;
}

bool CarryItem::chkCollide(const Vector2& pos, u64 uid) {
    return chkCollideCore(pos, uid, false);
}

bool CarryItem::chkCollideSwitch(const Vector2& pos) {
    return chkCollideCore(pos, 0, true);
}

void CarryItem::setCollideInterval(u32 interval) {
    _3C = interval;
}

void CarryItem::clearCheckRadiusPrevOwner() {
    _50 = IndiviUtil::CollideRadius(mKind);
}

bool CarryItem::isEnableCarry() const {
    return _1E;
}

void CarryItem::setIsEnableCarry(bool isEnableCarry) {
    _1E = isEnableCarry;
}

#define MF_FUNCTION getThrowPowerRate__Q43scn4step9carryitem9CarryItemCFv
f32 CarryItem::getThrowPowerRate() const {
    volatile u32 start;
    volatile u32 end;
    volatile u32 expected;
    f32 rate;
    u32 hash;
    u32 tail;
    u32 i;
    u32 limit;

    rate = (1.0f / 60.0f) * mThrowPower;
    hash = 0x811C9DC5;
    asm {
        bl      after1
        opword  MF_WORD(0x5C)
        opword  MF_WORD(0x60)
        opword  0x18623F81
        opword  0xF6D1DC01
    after1:
        mflr    r23
        lwz     r20, 0x0(r23)
        lwz     r29, 0x4(r23)
        stw     r20, end
        stw     r29, start
    }
    i = 1;
    tail = end;
    limit = tail - start + 1;
    for (; i != limit; i += 2) {
        hash ^= *(u16*)(tail - 1 - i);
        hash *= 0x01000181;
    }
    asm {
        bl      after2
        opword  MF_WORD(0xC4)
        opword  0x0672FC78
    after2:
        mflr    r16
        lwz     r28, 0x0(r16)
        stw     r28, expected
    }
    if (hash - expected != 0 || 1.0f < rate) {
        rate = 1.0f;
    }
    return rate;
}
#undef MF_FUNCTION

void CarryItem::setReleaseType(ReleaseType type) {
    _54 = type;
}

#define MF_FUNCTION setNextStateDefault__Q43scn4step9carryitem9CarryItemFv
void CarryItem::setNextStateDefault() {
    volatile u32 start;
    volatile u32 end;
    volatile u32 expected;
    u32 i;
    u32 base;
    u32 limit;
    u32 hash;

    asm {
        bl      after1
        opword  MF_WORD(0x24)
        opword  0x45CC12FE
    after1:
        mflr    r20
        lwz     r28, 0x0(r20)
        stw     r28, expected
        bl      after2
        opword  MF_WORD(0x3C)
        opword  0xB0177C80
        opword  0x88167290
        opword  MF_WORD(0x48)
    after2:
        mflr    r15
        lwz     r26, 0x0(r15)
        add     r26, r26, r15
        stw     r26, start
        lwz     r21, 0xc(r15)
        add     r26, r26, r21
        stw     r26, end
    }
    limit = end - start + 1;
    i = 1;
    base = start;
    hash = 0x811C9DDB;
    while (i != limit) {
        hash ^= *(u16*)(base + i - 1);
        hash *= 0x01000193;
        i += 2;
    }
    hash += hash << 3;
    hash ^= hash >> 11;
    hash += hash << 15;
    hash -= expected;
    hash = __cntlzw(hash);
    hash = (hash >> 5) + ((hash >> 5) * 47);
    if (hash == 0) {
        volatile u32 response;
        volatile u32 addend;
        volatile u32 base2;
        volatile u32 offset;

        asm {
            bl      after3
            opword  MF_WORD(0xEC)
            opword  0x88B9A393
            opword  0xB82DEF80
        after3:
            mflr    r17
            addi    r23, r17, 0x18
            mtlr    r23
            lwz     r27, 0x0(r17)
            stw     r27, -0x4(r1)
            stw     r23, 0x0(r1)
            stw     r17, 0x4(r1)
            blrl
            bl      after4
            opword  MF_WORD(0x11C)
            opword  0x5CC42490
            opword  MF_WORD(0x124)
        after4:
            mflr    r30
            lwz     r15, 0x0(r30)
            stw     r30, base2
            lwz     r27, 0x8(r30)
            stw     r15, offset
            stw     r27, addend
        }
        offset = offset + 0xB9;
        response = offset + addend;
        response = response + base2;
        asm {
            lwz     r28, response
            mtlr    r28
            blr
        }
    } else {
        switch (mKind) {
        case 0:
            mStateChanger->setNextState<abilitystar::StateBound, CarryItem*, bool, bool>(this, false, true);
            break;
        case 1:
            mStateChanger->setNextState<lockkey::StateFall, CarryItem*>(this);
            break;
        case 2:
            mStateChanger->setNextState<mtomatobox::StateFall, CarryItem*>(this);
            break;
        case 3:
            mStateChanger->setNextState<candle::StateFall, CarryItem*>(this);
            break;
        case 4:
            mStateChanger->setNextState<cracker::StateFall, CarryItem*>(this);
            break;
        case 5:
            mStateChanger->setNextState<invisiblestone::StateFall, CarryItem*>(this);
            break;
        case 6:
            mStateChanger->setNextState<balloonbomb::StateFall, CarryItem*, bool, bool>(this, false, false);
            break;
        case 7:
            mStateChanger->setNextState<stepshoe::StateFall, CarryItem*, f32>(this, 180.0f);
            break;
        case 8:
            mStateChanger->setNextState<prismshield::StateFall, CarryItem*>(this);
            break;
        case 10:
            mStateChanger->setNextState<repairparts::StateUse, CarryItem*>(this);
            break;
        }
    }
}
#undef MF_FUNCTION

void CarryItem::setNextStateDefaultExt() {
    setNextStateDefault();
    mStateChanger->changeStateIfPossible();
}

void CarryItem::setNextStateGather(item::Catcher& catcher) {
    if (!_20) {
        if (mUser.wasSet()) {
            mUser->clearTargetItem();
            mUser.reset();
        }
        mStateChanger->setNextState<common::StateGather, CarryItem*, std::tr1::reference_wrapper<item::Catcher> >(
            this, std::tr1::ref(catcher));
        mStateChanger->changeStateIfPossible();
    }
}

void CarryItem::reput() {
    mIsReputed = true;
    setupIndivi();
    setNextStateDefault();
}

void CarryItem::setReputStart(bool isReputStart) {
    _58 = isReputStart;
}

void CarryItem::incUseCount() {
    mUseCount++;
}

void CarryItem::setUseCount(u32 useCount) {
    mUseCount = useCount;
}

bool CarryItem::canGather() const {
    return _1F && !_20;
}

void CarryItem::setGatherOwnerUid(u64 uid) {
    _28 = uid;
}

u64 CarryItem::getGatherOwnerUid() const {
    return _28;
}

void CarryItem::setCanOpenDoor(bool canOpenDoor) {
    if (!_30 && canOpenDoor) {
        _34 = 15;
    }
    _30 = canOpenDoor;
}

void CarryItem::setIsGathered(bool isGathered) {
    _38 = isGathered;
}

bool CarryItem::isStageItem() const {
    return IndiviUtil::IsStageItem(mKind);
}

bool CarryItem::isFastReputItem() const {
    return _1C && IndiviUtil::IsFastReputItem(*this);
}

bool CarryItem::isWalkThroughItem() const {
    return IndiviUtil::IsWalkThroughItem(mKind);
}

// The original asks IsWalkThroughItem here as well.
bool CarryItem::isRunThroughItem() const {
    return IndiviUtil::IsWalkThroughItem(mKind);
}

bool CarryItem::isAirThroughItem() const {
    return IndiviUtil::IsAirThroughItem(mKind);
}

void CarryItem::onStepOver() {
    if (mKind == 3 && mUseCount != 1) {
        mModel->reqScript(1);
        mEffectBack->release();
        mUseCount = 2;
    }
}

void CarryItem::onSpaceJumpEnd() {
    setupIndivi();
}

Vector3 CarryItem::centerPos() const {
    return mLocation->pos() + Vector3(0.0f, 0.5f, 0.0f);
}

gobj::FootState& CarryItem::footState() {
    return mFootState.ref();
}

gobj::Location& CarryItem::location() {
    return mLocation.ref();
}

gobj::Move& CarryItem::move() {
    return mMove.ref();
}

chara::Model& CarryItem::model() {
    return mModel.ref();
}

chara::Effect& CarryItem::effectBack() {
    return mEffectBack.ref();
}

chara::Effect& CarryItem::effectWarp() {
    return mEffectWarp.ref();
}

ObjStop& CarryItem::objStop() {
    return mObjStop.ref();
}

chara::Lifetime& CarryItem::lifetime() {
    return mLifetime.ref();
}

MapColl& CarryItem::mapColl() {
    return mMapColl.ref();
}

chara::ObjCollLite& CarryItem::objColl() {
    return mObjColl.ref();
}

chara::Water& CarryItem::water() {
    return mWater.ref();
}

Flash& CarryItem::flash() {
    return mFlash.ref();
}

chara::WorldCage& CarryItem::worldCage() {
    return mWorldCage.ref();
}

util::StateChanger<IState, 256>& CarryItem::stateChanger() {
    return mStateChanger.ref();
}

// TODO: stand-ins, names unknown. The original tests the five super abilities through nested inline functions,
// each adding one kind to the one inside it.
inline bool IsSuperAbility2(const u32& kind) {
    return kind == 0x19 || kind == 0x1A;
}

inline bool IsSuperAbility3(const u32& kind) {
    return IsSuperAbility2(kind) || kind == 0x1B;
}

inline bool IsSuperAbility4(const u32& kind) {
    return IsSuperAbility3(kind) || kind == 0x1C;
}

inline bool IsSuperAbility(const u32& kind) {
    return IsSuperAbility4(kind) || kind == 0x1D;
}

#define MF_FUNCTION setupIndivi__Q43scn4step9carryitem9CarryItemFv
void CarryItem::setupIndivi() {
    volatile u32 start;
    volatile u32 end;
    volatile u32 expected;
    u32 i;
    u32 base;
    u32 limit;
    u32 hash;

    hash = 0x811C9E07;
    asm {
        bl      after1
        opword  0x18D2CF92
        opword  0xFEF1DD0A
        opword  MF_WORD(0x34)
        opword  0x24555401
        opword  0xE0C0C580
        opword  MF_WORD(0x40)
    after1:
        mflr    r28
        lwz     r15, 0x14(r28)
        lwz     r27, 0x8(r28)
        stw     r27, start
        stw     r15, end
    }
    limit = end - start + 1;
    base = start;
    i = -1;
    for (;;) {
        i += 2;
        if (i == limit) {
            break;
        }
        hash ^= *(u16*)(base + i - 1);
        hash *= 0x010001A7;
    }
    asm {
        bl      after2
        opword  MF_WORD(0x9C)
        opword  0xAD29DD0B
    after2:
        mflr    r21
        lwz     r30, 0x0(r21)
        stw     r30, expected
    }
    if (hash == expected) {
        switch (mKind) {
        case 0: {
            if (!IsSuperAbility(_18)) {
                mModel->model().g3dModel().nodeByName("SeatL").setVisibilityBelow(false);
            }
            mVacuumReceiver->setAbilityKind(static_cast<hero::AbilityKind>(_18));
            _3C = 150;
            break;
        }
        case 1:
            mEffect->requestN(static_cast<effect::Kind>(0x357), mModel->model().g3dModel().nodeByName("AngleL"));
            break;
        case 4:
            mModel->rotCtrl().setRotHTargetDefault(90.0f);
            if (mUseCount < mParam.cracker()._8) {
                mModel->reqScript(0);
                mModel->anim().setFrameRate(0.0f);
            } else {
                mModel->reqScript(1);
            }
            break;
        case 5:
            mEffectWarp->requestN(static_cast<effect::Kind>(0x348), mModel->model().g3dModel().nodeByName("ControlL"));
            break;
        case 7: {
            mModel->rotCtrl().setRotHTargetDefault(90.0f);
            const stepshoe::Param& param = mParam.stepShoe();
            bool isWarn = mUseCount >= param._14;
            bool isDanger = mUseCount >= param._18;
            u32 anim = 9;
            if (isDanger) {
                anim = 11;
            } else if (isWarn) {
                anim = 10;
            }
            model().anim().subAnimSet(0, anim, 3);
            model().anim().subAnimAccessor(0).start(true);
            break;
        }
        case 8:
            break;
        }
    } else {
        volatile u32 unused;
        volatile u32 base2;
        volatile u32 offset;
        volatile u32 response;

        asm {
            bl      after3
            opword  MF_WORD(0x3A8)
        after3:
            mflr    r29
            lwz     r27, 0x0(r29)
            stw     r27, -0x4(r1)
            stw     r29, 0x0(r1)
            stw     r27, -0x4(r1)
            stw     r29, -0x8(r1)
            mtlr    r27
            bl      after4
            opword  MF_WORD(0x3CC)
            opword  0x80893990
            opword  0x2034F893
            opword  MF_WORD(0x3D8)
        after4:
            mflr    r23
            stw     r23, base2
            lwz     r25, 0x0(r23)
            stw     r25, offset
            lwz     r19, 0xc(r23)
            stw     r19, unused
        }
        offset = offset - 0xF4;
        unused = 0;
        response = offset;
        response = response + base2;
        asm {
            lwz     r27, response
            mtlr    r27
            blr
        }
    }
}
#undef MF_FUNCTION

#define MF_FUNCTION put__Q43scn4step9carryitem9CarryItemFRCQ43scn4step9carryitem4Desc
void CarryItem::put(const Desc& desc) {
    volatile u32 start;
    volatile u32 end;
    volatile u32 expected;
    u32 hash;
    u32 last;
    u32 value;
    u32 i;
    u32 limit;

    hash = 0xB3;
    reset();
    asm {
        bl      after1
        opword  MF_WORD(0x28)
    after1:
        mflr    r27
        lwz     r23, 0x0(r27)
        add     r23, r23, r27
        stw     r23, start
        bl      after2
        opword  0xA0EDF803
        opword  0x1C576990
        opword  MF_WORD(0x48)
    after2:
        mflr    r27
        lwz     r26, 0x8(r27)
        add     r23, r23, r26
        stw     r23, end
    }
    mUseCount = desc.useCount;
    limit = end - start + 1;
    i = 1;
    last = end - 1;
    for (;;) {
        if (i == limit) {
            break;
        }
        value = (hash << 4) ^ (hash >> 28);
        hash = value ^ *(u16*)(last - i);
        i += 2;
    }
    setNextStateDefault();
    asm {
        bl      after3
        opword  MF_WORD(0xB4)
        opword  0xDAAC6C0F
    after3:
        mflr    r21
        lwz     r23, 0x0(r21)
        stw     r23, expected
    }
    hash += hash << 3;
    mStateChanger->changeStateIfPossible();
    hash ^= hash >> 11;
    hash += hash << 15;
    if (hash - expected == 0 && isDisableReputItem()) {
        deadProcReleaseEffect();
    } else if (hash - expected == 0 && IndiviUtil::IsUniqueItem(mKind) &&
               mComponent.carryItemManager().isExistObj(mKind, _18)) {
        deadProcReleaseEffect();
    }
}
#undef MF_FUNCTION

#define MF_FUNCTION reset__Q43scn4step9carryitem9CarryItemFv
void CarryItem::reset() {
    volatile u32 start;
    volatile u32 end;
    volatile u32 expected;
    u32 i;
    u32 last;
    u32 limit;
    u32 hash;

    mIsDead = false;
    resetUseCount();
    asm {
        bl      after1
        opword  MF_WORD(0x30)
        opword  0x3C5E3480
        opword  0x3D67150B
        opword  MF_WORD(0x3C)
        opword  0x00941781
    after1:
        mflr    r28
        lwz     r15, 0xc(r28)
        lwz     r16, 0x0(r28)
        add     r16, r16, r28
        stw     r16, start
        add     r15, r15, r16
        stw     r15, end
    }
    resetReleaseType();
    Vector2 pos = _C;
    hash = 0x811C9E29;
    bool hasGenerator = mObjGenerator != 0;
    if (hasGenerator) {
        pos = mObjGenerator->pos();
    }
    mLocation->setPos(pos.toVector3());
    mLocation->updatePrevPos();
    mMapColl->reset();
    mMove->resetVelocity();
    asm {
        bl      after2
        opword  MF_WORD(0xF4)
        opword  0x93A42223
    after2:
        mflr    r26
        lwz     r17, 0x0(r26)
        stw     r17, expected
    }
    mTarget->setIsRightDir(true);
    mModel->setScale(Vector3::ALL_ONE * IndiviUtil::DefaultScale(*this));
    mModel->setVisibility(true);
    limit = end - start + 1;
    i = 1;
    last = end;
    mModel->rotCtrl().resetRot();
    mModel->shake().clear();
    for (;;) {
        if (i == limit) {
            break;
        }
        hash ^= *(u16*)(last - 1 - i);
        hash *= 0x010001AB;
        i += 2;
    }
    mModel->procFixPos();
    mFlash->unset();
    if (hash != expected) {
        volatile u32 offset;
        volatile u32 subtrahend;
        volatile u32 response;
        volatile u32 base;

        asm {
            stw     r18, -0x4(r1)
            bl      after3
            opword  MF_WORD(0x228)
            opword  0x40088C93
        after3:
            mflr    r18
            lwz     r14, 0x0(r18)
            stw     r14, 0x0(r1)
            stw     r18, 0x4(r1)
            mtlr    r14
            bl      after4
            opword  MF_WORD(0x248)
            opword  0x8C4CD190
            opword  0x34921C81
            opword  MF_WORD(0x254)
        after4:
            mflr    r21
            lwz     r15, 0xc(r21)
            stw     r15, subtrahend
            lwz     r15, 0x0(r21)
            stw     r21, base
            stw     r15, offset
        }
        offset = offset + 0x76;
        response = offset - subtrahend;
        response = response + base;
        asm {
            lwz     r24, response
            mtlr    r24
            blr
        }
    } else if (mShadow.isConstruct()) {
        mGroundChecker->update();
        mShadow->setVisibility(true);
        mShadow->update();
    }
}
#undef MF_FUNCTION

void CarryItem::deadProc() {
    if (mUser.wasSet()) {
        mUser->clearTargetItem();
        mUser.reset();
    }
    mObjColl->clearAttack();
    mIsDead = true;
}

void CarryItem::deadProcReleaseEffect() {
    mEffect->releaseAndVanish();
    mEffectBack->releaseAndVanish();
    mEffectWarp->releaseAndVanish();
    deadProc();
}

bool CarryItem::isDisableReputItem() const {
    if (mKind == 1 && StorageAccessor::GetLockKeyUsed(mComponent, _18)) {
        return true;
    }
    if (isStageItem() &&
        StorageAccessor::IsExistIgnoreObj(mComponent, mComponent.context().mapKind, reinterpret_cast<const hel::math::Vec2&>(_C))) {
        return true;
    }
    return false;
}

bool CarryItem::canShowDarknessLight() const {
    if (!mDarknessLight.isConstruct()) {
        return false;
    }
    if (mModel->isVisible()) {
        return true;
    }
    return _58;
}

}}}  // namespace scn::step::carryitem
