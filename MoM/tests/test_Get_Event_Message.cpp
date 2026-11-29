// Get_Event_Message() (WZD o081p02): composes the event message from an EVENTMSG.LBX record, replacing the data bytes $80..$94 with text.
// The asm reads the byte with `mov al, [bx] / mov ah, 0 / sub ax, 128` (unsigned), then `cmp bx, 20 / jbe` into the jump table. The
// reconstruction switched on a plain (signed) char minus 128, so on MSVC/x86 every data byte came out negative, fell to the default case
// and was copied through untranslated: the Donation message lost its gold amount (GitHub issue #34). Also, $90 must strcat " thousand"
// after the number (asm: `mov ax, offset cnst_EventMsg_2 / ... / call strcat`), not strcpy it over the whole message.
//
// The test writes its own small EVENTMSG.LBX (one entry, 57 records of 200 bytes) in a subdirectory it changes into, so it needs no game data and
// never touches the real EVENTMSG.LBX staged next to MOM_tests.exe.

#include <gtest/gtest.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>

#ifdef _WIN32
#include <direct.h>
#define TEST_CHDIR _chdir
#define TEST_MKDIR(_path_) _mkdir(_path_)
#else
#include <sys/stat.h>
#include <unistd.h>
#define TEST_CHDIR chdir
#define TEST_MKDIR(_path_) mkdir((_path_), 0755)
#endif

#ifdef __cplusplus
extern "C" {
#endif
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOM_DEF.h"
#include "../../MoX/src/MOX_DAT.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../src/EVENTS.h"

extern int16_t m_current_event;
extern int16_t m_event_message_type;
extern int16_t EVNT_MsgDataValue;
extern int16_t EVNT_LostPopulation;
extern SAMB_ptr m_event_message_record;
extern char * m_event_message;

extern int16_t lbxload_lbx_header_flag;
extern FILE * lbxload_fptr;
extern int64_t DBG_lbxload_fptr;
#ifdef __cplusplus
}
#endif

static const char TEST_DIRECTORY[] = "test_Get_Event_Message";
static const int TEST_EVENTMSG_RECORD_COUNT = 57;  // through record 56 = ((et_Donation - 1) * 7) + 0
static const int TEST_EVENTMSG_RECORD_SIZE = 200;  // Get_Event_Message() loads one 200-byte record

static const char TEST_RECORD_METEOR[] = "killing \x90 townsfolk.";  // record 0 = ((et_Meteor - 1) * 7) + 0
static const char TEST_RECORD_DONATION[] = "Donation! A wealthy merchant has decided to support your cause with a contribution of \x83 gold.";  // record 56, as in the 1.31 EVENTMSG.LBX

class Get_Event_Message_test : public ::testing::Test
{
protected:
    uint8_t record_buffer[TEST_EVENTMSG_RECORD_SIZE + 16];
    char message_buffer[500];
    SAMB_ptr saved_record = nullptr;
    char * saved_message = nullptr;
    bool in_test_directory = false;

    static void Close_Cached_LBX(void)
    {
        if(lbxload_fptr != NULL)
        {
            fclose(lbxload_fptr);
        }
        lbxload_fptr = NULL;
        DBG_lbxload_fptr = 0;
        lbxload_lbx_header_flag = ST_FALSE;
    }

    static void Write_Test_EVENTMSG_LBX(void)
    {
        static uint8_t lbx[512 + 4 + (TEST_EVENTMSG_RECORD_COUNT * TEST_EVENTMSG_RECORD_SIZE)];
        uint32_t entry_start = 512;
        uint32_t entry_end = (uint32_t)sizeof(lbx);
        FILE * fp = NULL;
        memset(lbx, 0, sizeof(lbx));
        lbx[0] = 1;  // num_entries
        lbx[2] = 0xAD;  // LBX_MAGSIG 0xFEAD
        lbx[3] = 0xFE;
        memcpy(&lbx[8], &entry_start, 4);
        memcpy(&lbx[12], &entry_end, 4);
        lbx[512 + 0] = (uint8_t)(TEST_EVENTMSG_RECORD_COUNT & 0xFF);
        lbx[512 + 1] = (uint8_t)(TEST_EVENTMSG_RECORD_COUNT >> 8);
        lbx[512 + 2] = (uint8_t)(TEST_EVENTMSG_RECORD_SIZE & 0xFF);
        lbx[512 + 3] = (uint8_t)(TEST_EVENTMSG_RECORD_SIZE >> 8);
        memcpy(&lbx[512 + 4 + (0 * TEST_EVENTMSG_RECORD_SIZE)], TEST_RECORD_METEOR, sizeof(TEST_RECORD_METEOR));
        memcpy(&lbx[512 + 4 + (56 * TEST_EVENTMSG_RECORD_SIZE)], TEST_RECORD_DONATION, sizeof(TEST_RECORD_DONATION));
        fp = fopen("EVENTMSG.LBX", "wb");
        ASSERT_NE(fp, nullptr) << "cannot write EVENTMSG.LBX in the working directory";
        fwrite(lbx, 1, sizeof(lbx), fp);
        fclose(fp);
    }

    void SetUp() override
    {
        Close_Cached_LBX();
        TEST_MKDIR(TEST_DIRECTORY);  // already there is fine; the chdir below is what must succeed
        ASSERT_EQ(TEST_CHDIR(TEST_DIRECTORY), 0) << "cannot change into " << TEST_DIRECTORY;
        in_test_directory = true;
        Write_Test_EVENTMSG_LBX();
        saved_record = m_event_message_record;
        saved_message = m_event_message;
        memset(record_buffer, 0, sizeof(record_buffer));
        memset(message_buffer, 0, sizeof(message_buffer));
        m_event_message_record = (SAMB_ptr)record_buffer;
        m_event_message = message_buffer;
    }

    void TearDown() override
    {
        Close_Cached_LBX();
        if(in_test_directory == true)
        {
            remove("EVENTMSG.LBX");
            TEST_CHDIR("..");
            in_test_directory = false;
        }
        m_event_message_record = saved_record;
        m_event_message = saved_message;
    }
};

TEST_F(Get_Event_Message_test, DonationShowsGoldAmount)
{
    m_current_event = et_Donation;
    m_event_message_type = 0;
    EVNT_MsgDataValue = 345;
    Get_Event_Message();
    EXPECT_STREQ(m_event_message, "Donation! A wealthy merchant has decided to support your cause with a contribution of 345 gold.");
}

TEST_F(Get_Event_Message_test, LostPopulationAppendsThousand)
{
    m_current_event = et_Meteor;
    m_event_message_type = 0;
    EVNT_LostPopulation = 3;
    Get_Event_Message();
    EXPECT_STREQ(m_event_message, "killing 3 thousand townsfolk.");
}

TEST_F(Get_Event_Message_test, NoLostPopulationSaysNo)
{
    m_current_event = et_Meteor;
    m_event_message_type = 0;
    EVNT_LostPopulation = 0;
    Get_Event_Message();
    EXPECT_STREQ(m_event_message, "killing no townsfolk.");
}
