#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// Seconds between NTP epoch (Jan 1, 1900) and Unix epoch (Jan 1, 1970).
static const uint32_t NTP_UNIX_DELTA = 2208988800UL;

// NTP seconds == NTP_UNIX_DELTA corresponds to Unix time 0 (Unix epoch origin).
TEST(NTP_UT, GetUnixEpoch_UnixEpochOrigin)
{
    uint32_t ntpTime[2] = { NTP_UNIX_DELTA, 0 };
    NTP ntp(ntpTime);
    EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// Well-known reference: 2000-01-01 00:00:00 UTC is Unix time 946684800.
// The corresponding NTP seconds value is 946684800 + NTP_UNIX_DELTA = 3155673600.
TEST(NTP_UT, GetUnixEpoch_Year2000)
{
    const time_t unix2000  = 946684800;
    const uint32_t ntp2000 = (uint32_t)(unix2000 + NTP_UNIX_DELTA);
    uint32_t ntpTime[2] = { ntp2000, 0 };
    NTP ntp(ntpTime);
    EXPECT_EQ(unix2000, ntp.getUnixEpoch());
}

// Round-trip: Unix time -> NTP -> Unix must be lossless.
TEST(NTP_UT, GetNTPTime_RoundTrip)
{
    const time_t original = 946684800; // 2000-01-01 00:00:00 UTC
    uint32_t ntpSeed[2] = { (uint32_t)(original + NTP_UNIX_DELTA), 0 };
    NTP ntp(ntpSeed);

    uint32_t ntpOut[2] = { 0, 0 };
    ntp.getNTPTime(original, ntpOut);

    EXPECT_EQ(ntpSeed[0], ntpOut[0]);
    EXPECT_EQ((uint32_t)0, ntpOut[1]);

    NTP ntp2(ntpOut);
    EXPECT_EQ(original, ntp2.getUnixEpoch());
}

// Current time sanity: result must be after year 2000.
TEST(NTP_UT, GetUnixEpoch_CurrentTimeIsPlausible)
{
    time_t now = time(NULL);
    cout << "Unix time now = " << now << endl;
    uint32_t ntpNow[2] = { (uint32_t)(now + NTP_UNIX_DELTA), 0 };
    NTP ntp(ntpNow);
    EXPECT_GT(ntp.getUnixEpoch(), (time_t)946684800);
}