/**
 * @brief A basic sound.
 */

#pragma once

#include <cstdint>

#include <nn/atk/MixParameter.h>
#include <nn/atk/atk_AuxBus.h>
#include <nn/atk/detail/HardwareManager.h>

namespace nn::atk {
class SoundActor;
class SoundPlayer;

/// Selects how the sound is mixed into the output channels. The default mode uses the sound's
/// pan and volume; the speaker balance mode applies explicit per-channel mix parameters.
enum MixMode {
    MixMode_Default = 0,
    MixMode_SpeakerBalance = 1,
};

namespace detail {
class PlayerHeap;
class ExternalSoundPlayer;

class BasicSound {
public:
    BasicSound();
    virtual ~BasicSound();

    virtual void Initialize();
    virtual void Finalize();
    virtual bool IsPrepared() const = 0;
    virtual bool IsAttachedTempSpecialHandle() = 0;
    virtual void DetachTempSpecialHandle() = 0;
    virtual void OnUpdatePlayerPriority();
    virtual void UpdateMoveValue();
    virtual void OnUpdateParam();

    void SetPriority(int32_t, int32_t);
    void GetPriority(int32_t*, int32_t*) const;
    void ClearIsFinalizedForCannotAllocatedResourceFlag();
    void SetId(uint32_t newID);
    bool IsAttachedGeneralHandle();
    void DetachGeneralHandle();
    bool IsAttachedTempGeneralHandle();
    void DetachTempGeneralHandle();
    void StartPrepared();
    void Stop(int32_t);
    void SetPlayerPriority(int32_t);
    void ForceStop();
    void Pause(bool, int32_t);
    void Mute(bool, int32_t);
    void SetAutoStopCounter(int32_t);
    void FadeIn(int32_t);
    bool IsPause() const;
    bool IsMute() const;
    void Update();
    void UpdateParam();
    void CalculateVolume() const;
    float CalculatePitch() const;
    float CalculateLpfFrequency() const;
    uint32_t CalculateOutLineFlag() const;
    void CalculateBiquadFilter(int32_t*, float*) const;
    void AttachPlayerHeap(nn::atk::detail::PlayerHeap*);
    void DetachPlayerHeap(nn::atk::detail::PlayerHeap*);
    void AttachSoundPlayer(nn::atk::SoundPlayer*);
    void DetachSoundPlayer(nn::atk::SoundPlayer*);
    void AttachSoundActor(nn::atk::SoundActor*);
    void DetachSoundActor(nn::atk::SoundActor*);
    void AttachExternalSoundPlayer(nn::atk::detail::ExternalSoundPlayer*);
    void DetachExternalSoundPlayer(nn::atk::detail::ExternalSoundPlayer*);
    uint32_t GetRemainingFadeFrames() const;
    uint32_t GetRemainingPauseFadeFrames() const;
    uint32_t GetRemainingMuteFadeFrames() const;
    void SetInitialVolume(float vol);
    float GetInitialVolume() const;
    void SetVolume(float, int32_t);
    int32_t GetVolume() const;
    void SetPitch(float);
    float GetPitch() const;
    void SetLpfFreq(float);
    float GetLpfFreq() const;
    void SetBiquadFilter(int32_t, float);
    void GetBiquadFilter(int32_t*, float*) const;
    void SetOutputLine(uint32_t);
    uint32_t GetOutputLine() const;
    void ResetOutputLine();
    void SetMixMode(nn::atk::MixMode);
    nn::atk::MixMode GetMixMode();
    void SetPan(float);
    float GetPan() const;
    void SetSurroundPan(float);
    float GetSurroundPan() const;
    void SetMainSend(float);
    float GetMainSend() const;
    void SetFxSend(nn::atk::AuxBus bus, float volume);
    void SetOutputChannelMixParameter(nn::atk::OutputDevice device, uint32_t channelIndex,
                                      nn::atk::MixParameter parameter);

    /// Output volume and speaker gains of one output device.
    struct OutputParam {
        float volume;                           // 0x00
        float _04;                              // 0x04
        nn::atk::MixParameter mixParameter[3];  // 0x08
    };

    uint64_t* _8;                        // nn::atk::detail::PlayerHeap*
    uint64_t* _10;                       // nn::atk::SoundHandle*
    uint64_t* _18;                       // nn::atk::SoundHandle*
    nn::atk::SoundPlayer* mSoundPlayer;  // _20
    uint64_t* _28;                       // nn::atk::SoundActor*
    uint64_t* _30;                       // nn::atk::detail::ExternalSoundPlayer*
    uint64_t* _38;                       // nn::atk::SoundArchive*
    uint8_t _40[0xE8 - 0x40];
    int8_t mPriority;          // _E8
    int8_t mBiquadFilterType;  // _E9
    uint8_t _EA[0xF4 - 0xEA];
    int32_t mAutoStopCounter;  // _F4
    uint8_t _F8[0x100 - 0xF8];
    uint32_t mID;               // _100
    int32_t mInstanceId;        // _104
    float mInitialVolume;       // _108
    float mPitch;               // _10C
    float mLpfFreq;             // _110
    float mBiquadFilterParam;   // _114
    uint32_t mOutputLine;       // _118
    float mVolume;              // _11C
    float mVolumeTarget;        // _120
    int32_t mVolumeFrames;      // _124
    int32_t mVolumeCounter;     // _128
    nn::atk::MixMode mMixMode;  // _12C
    float mPan;                 // _130
    float mSurroundPan;         // _134
    float mMainSend;            // _138
    float mFxSend[3];           // _13C

    // Only the TV output has speaker balance parameters, but the accessors index this array with
    // the output device.
    OutputParam mOutputParam[1];  // _148

    uint8_t _198[0x1E0 - 0x198];

    static uint64_t g_LastInstanceId;
};
static_assert(sizeof(BasicSound) == 0x1E0, "nn::atk::detail::BasicSound size mismatch");
}  // namespace detail
}  // namespace nn::atk
