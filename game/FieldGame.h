#pragma once

#include <game/FieldGameMode.h>
#include <game/FieldPlayerData.h>
#include <game/InfoStats.h>
#include <player/PlayerEnum.h>

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>

// Allocates or clears the 0x14-byte checkpoint block; returns the block pointer or null.
// Address: 0x024BAC50
u32 sub_024BAC50(void* storage);

class FieldGameData
{
public:
    // Address: 0x024C1B04
    FieldGameData();

    FieldPlayerData& getPlayerData(s32 index)
    {
        return mPlayerData[index];
    }

    const FieldPlayerData& getPlayerData(s32 index) const
    {
        return mPlayerData[index];
    }

    s32 getPlayerCoinNum(s32 index) const
    {
        return mPlayerData[index].coin_cnt;
    }

    void setPlayerCoinNum(s32 index, s32 num)
    {
        mPlayerData[index].coin_cnt = num;
    }

    s32 getCoinNum() const
    {
        return mCoinNum;
    }

    // Scans player slots (+0x14, stride 0x48) for a matching character word at +0x0C; returns the index or -1.
    // Address: 0x024C1DF0
    s32 sub_024C1DF0(u32 character);

    // Swaps two player slot records at +0x14 (stride 0x48); indices >= 4 use slot 0.
    // Address: 0x024C1E8C
    void sub_024C1E8C(s32 dest_index, s32 src_index);

    // For each save-record character word, finds the matching player slot and swaps it into position i.
    // Address: 0x024C1F50
    void sub_024C1F50(void* record_character_words);

    // Reorders player entries so each slot character (+0x0C) matches the four save-record bytes.
    // Address: 0x024C1FC4
    void sub_024C1FC4(u8 record_10, u8 record_11, u8 record_12, u8 record_13);

    // Stores the field-wide coin total at +0x134.
    // Address: 0x024C203C
    void setCoinNum(s32 num);

    // Clears each player coin count at guest offset +0x30 within every player slot.
    // Address: 0x024C2044
    void clearAllPlayerCoinNums();

    const FieldGameMode& getGameMode() const
    {
        return mGameMode;
    }

    InfoStats& getStatsData()
    {
        return mStatsData;
    }

    const InfoStats& getStatsData() const
    {
        return mStatsData;
    }

    // Compares checkpoint world and course bytes with the given pair.
    // Address: 0x024BADCC
    s32 getCheckPointIndexIfMatches(s32 world_no, s32 course_no) const;

    // Clears checkpoint index, world/course/goto bytes, and banner digits.
    // Address: 0x024BAD4C
    void clearCheckPoint();

    // Stores checkpoint index, map bytes, per-slot bytes at +0x0C/+0x0E, and three banner digits.
    // Address: 0x024BADF4
    void setCheckPoint(s32 index, u8 entry_c, u8 entry_e, u32 word_at_8, u8 world, u8 course, u8 file,
                       u32 goto_no, const u8* banner);

    // Fills CourseInfo next map-entry fields from checkpoint state and game mode.
    // Address: 0x024C2230
    void sub_024C2230(u32 mode_unused);

private:
    u32                 mCheckPoint[0x14 / sizeof(u32)];    // TODO: CheckPoint
    sead::SafeArray<
        FieldPlayerData,
        cPlayerNum
    >                   mPlayerData;
    s32                 mCoinNum;
    u32                 _138[(0x15C - 0x138) / sizeof(u32)];
    FieldGameMode       mGameMode;
    u32                 _160[(0x1A8 - 0x160) / sizeof(u32)];
    InfoStats           mStatsData;
    bool                _1e0;
};
static_assert(sizeof(FieldGameData) == 0x1E4);

class FieldGame
{
    // createInstance()                             Address: 0x024C2660
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D1604
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024C26F4
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D1608
    // SingletonDisposer_::vtbl                     Address: 0x100B7610
    SEAD_SINGLETON_DISPOSER(FieldGame)

public:
    FieldGameData& getGameData()
    {
        return mGameData;
    }

private:
    FieldGameData   mGameData;
};
static_assert(sizeof(FieldGame) == 0x1F4);
