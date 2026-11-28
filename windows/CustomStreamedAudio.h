#ifndef CUSTOM_STREAMED_AUDIO_H
#define CUSTOM_STREAMED_AUDIO_H

#include "WindowBase.h"
#include "threadSafeQueue.h"
#include <string>
#include <unordered_map>
#include <vector>

typedef union IntFloat {
    float f;
    uint32_t i;
} IntFloat;

typedef struct SeqMetaInfo {
    IntFloat loopStart;
    IntFloat loopEnd;
    float fadeInSeconds = 0.0f;
    float fadeOutSeconds = 0.0f;
    bool fanfare;
} SeqMetaInfo;

// A song already packed in an opened archive. Its audio is never re-encoded; saving only rewrites its XMLs.
typedef struct ArchiveSong {
    std::string name;
    uint64_t numFrames;
    uint64_t sampleRate;
    uint64_t loopStart;
    // 0 loops at the end of the song.
    uint64_t loopEnd;
    float fadeInSeconds;
    float fadeOutSeconds;
    bool stereo;
    bool fanfare;
    bool wasFanfare;
    bool edited;
} ArchiveSong;

class CustomStreamedAudioWindow : public WindowBase {
public:
    CustomStreamedAudioWindow() = default;
    ~CustomStreamedAudioWindow();
    void DrawWindow() override;
    int GetRadioState() const;
    char* GetSavePath() const;
    bool GetLoopTimeType() const;
    bool GetTranscode() const;
private:
    void DrawPendingFilesList();
    void OpenExistingArchive();
    bool LoadArchiveSongs(const char* path);
    void ClearPathBuff();
    void ClearSaveBuff();
    void ClearFanfareMap();
    void FillFanfareMap();
    std::vector<char*> mFileQueue;
    std::unordered_map<char*, SeqMetaInfo> mSeqMetaMap;
    std::vector<ArchiveSong> mArchiveSongs;
    std::string mArchivePath;
    size_t mUnreadSongs = 0;
    bool mReloadArchive = false;
    char* mPathBuff = nullptr;
    char* mSavePath = nullptr;
    unsigned int fileCount = 0;
    int mRadioState = 2;
    bool mThreadStarted = false;
    bool mThreadIsDone = false;
    bool mPackAsArchive = true;
    bool mLoopIsISamples = false;
    bool mTranscodeToOpus = true;
};

#endif
