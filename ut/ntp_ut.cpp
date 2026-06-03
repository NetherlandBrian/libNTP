#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// NTP timestamp for Unix epoch 0 (Jan 1 1970 00:00:00 UTC)
static const uint32_t NTP_AT_UNIX_ZERO = 2208988800UL;

// getUnixEpoch: NTP seconds 2208988800 must map to Unix time 0
TEST(NTP_UT, UnixEpochIsZeroAtNtpOffset)
{
    uint32_t ntpTime[2] = { NTP_AT_UNIX_ZERO, 0 };
    NTP ntp(ntpTime);
    EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// getUnixEpoch: an arbitrary known Unix timestamp
TEST(NTP_UT, UnixEpochKnownValue)
{
    // Unix time 1000000000 (Sep 9 2001) => NTP = 1000000000 + 2208988800 = 3208988800
    uint32_t ntpTime[2] = { 3208988800UL, 0 };
    NTP ntp(ntpTime);
    EXPECT_EQ((time_t)1000000000L, ntp.getUnixEpoch());
}

// getNTPTime: round-trip from Unix time back to NTP seconds must be lossless
TEST(NTP_UT, NtpRoundTrip)
{
    uint32_t ntpIn[2] = { 3208988800UL, 0 };
    NTP ntp(ntpIn);

    time_t unix = ntp.getUnixEpoch();
    EXPECT_EQ((time_t)1000000000L, unix);

    uint32_t ntpOut[2] = { 0, 0 };
    ntp.getNTPTime(unix, ntpOut);
    EXPECT_EQ(ntpIn[0], ntpOut[0]);
    EXPECT_EQ(0U, ntpOut[1]);
}

// getNTPTime: Unix epoch 0 must produce NTP offset seconds
TEST(NTP_UT, NtpTimeAtUnixZero)
{
    uint32_t ntpTime[2] = { NTP_AT_UNIX_ZERO, 0 };
    NTP ntp(ntpTime);

    uint32_t out[2] = { 0, 0 };
    ntp.getNTPTime((time_t)0, out);
    EXPECT_EQ(NTP_AT_UNIX_ZERO, out[0]);
    EXPECT_EQ(0U, out[1]);
}

TEST(NTP_UT, UnixEpochTime)
{
    time_t now;
    now = time(NULL);
    cout << "Time now = " << now << endl;
    EXPECT_TRUE(true);
}