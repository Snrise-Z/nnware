/**
 * @brief Sound archive and sound actor definitions.
 */

#pragma once

#include <cstdint>

namespace nn::atk {

namespace detail {
class SoundArchiveFileReader;
}  // namespace detail

/// Base class of the sound archives that the sound system plays sounds from.
class SoundArchive {
public:
    /// Player information read out of the sound archive's player info block.
    struct SoundArchivePlayerInfo {
        int32_t mSequenceSoundCount;       // 0x00
        int32_t mSequenceSoundTrackCount;  // 0x04
        int32_t mStreamSoundCount;         // 0x08
        int32_t mStreamSoundTrackCount;    // 0x0c
        int32_t mStreamChannelCount;       // 0x10
        int32_t mWaveSoundCount;           // 0x14
        int32_t mWaveSoundTrackCount;      // 0x18
        int32_t mStreamBufferTimes;        // 0x1c
        bool mIsAdvancedWaveSoundEnabled;  // 0x20
    };

    struct SequenceSoundInfo;

    SoundArchive();
    virtual ~SoundArchive();

    /// Whether a sound archive file has been opened.
    bool IsAvailable() const;

    void Initialize(detail::SoundArchiveFileReader* fileReader);
    void Finalize();

    const char* GetItemLabel(uint32_t id) const;
    uint32_t GetItemId(const char* label) const;

    /// Reads the player information out of the archive. Returns whether it could be read.
    bool ReadSoundArchivePlayerInfo(SoundArchivePlayerInfo*) const;

    /// Number of files the archive contains.
    uint32_t detail_GetFileCount() const;

    /// Address of the file with the given id; null if the files are not loaded into memory.
    virtual const void* detail_GetFileAddress(uint32_t id) const = 0;

    /// Size of the buffer that OpenStream() expects to be passed.
    virtual uint64_t detail_GetRequiredStreamBufferSize() const = 0;

    /// Hooks called by the sound system around every file access.
    virtual void FileAccessBegin() const {}
    virtual void FileAccessEnd() const {}

    /// Whether this is an add-on archive rather than a regular sound archive.
    virtual bool IsAddon() const { return false; }

    /// Opens a stream that reads the file with the given offset and size.
    virtual void* OpenStream(void* buffer, uint64_t bufferSize, int64_t offset,
                             uint64_t size) const = 0;

    /// Opens a stream for a file that is stored outside of the archive.
    virtual void* OpenExtStream(void* buffer, uint64_t bufferSize, const char* path,
                                void* extBuffer, uint64_t extSize) const = 0;

private:
    detail::SoundArchiveFileReader* mFileReader;  // 0x08
    uint8_t _10[0x288];                           // 0x10
    int32_t mFileBlockOffset;                     // 0x298
    uint8_t _29c[4];                              // 0x29c
};
static_assert(sizeof(SoundArchive) == 0x2a0, "nn::atk::SoundArchive size mismatch");

class SoundActor  // Inherits SoundStartable, size: 0x7C
{
public:
    virtual ~SoundActor();
    uint8_t data[0x7C - 0x4];
};

}  // namespace nn::atk
