#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// NTP seconds between the NTP epoch (Jan 1, 1900) and the Unix epoch (Jan 1, 1970).
static const uint32_t NTP_UNIX_DELTA = 2208988800UL;

// Known NTP/Unix pair: Unix time 0 corresponds to NTP seconds == NTP_UNIX_DELTA.
TEST(NTP_UT, GetUnixEpoch_UnixEpochOrigin)
{
    uint32_t ntpTime[2] = { NTP_UNIX_DELTA, 0 };
    NTP ntp(ntpTime);
    EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// A well-known reference: 2000-01-01 00:00:00 UTC is Unix time 946684800.
// The corresponding NTP seconds value is 946684800 + NTP_UNIX_DELTA = 3155673600.
TEST(NTP_UT, GetUnixEpoch_Year2000)
{
    const time_t unix2000   = 946684800;
    const uint32_t ntp2000  = (uint32_t)(unix2000 + NTP_UNIX_DELTA);
    uint32_t ntpTime[2] = { ntp2000, 0 };
    NTP ntp(ntpTime);
    EXPECT_EQ(unix2000, ntp.getUnixEpoch());
}

// Verify round-trip: convert a Unix time to NTP and back.
TEST(NTP_UT, GetNTPTime_RoundTrip)
{
    const time_t original = 946684800; // 2000-01-01 00:00:00 UTC
    uint32_t ntpSeed[2] = { (uint32_t)(original + NTP_UNIX_DELTA), 0 };
    NTP ntp(ntpSeed);

    uint32_t ntpOut[2] = { 0, 0 };
    ntp.getNTPTime(original, ntpOut);

    EXPECT_EQ(ntpSeed[0], ntpOut[0]);
    EXPECT_EQ((uint32_t)0, ntpOut[1]);

    // And converting back must yield the original Unix timestamp.
    NTP ntp2(ntpOut);
    EXPECT_EQ(original, ntp2.getUnixEpoch());
}

// Current time sanity check: result must be a positive, plausible Unix timestamp.
TEST(NTP_UT, GetUnixEpoch_CurrentTimeIsPlausible)
{
    time_t now = time(NULL);
    cout << "Unix time now = " << now << endl;
    uint32_t ntpNow[2] = { (uint32_t)(now + NTP_UNIX_DELTA), 0 };
    NTP ntp(ntpNow);
    time_t result = ntp.getUnixEpoch();
    // Must be positive and within a reasonable range (after year 2000).
    EXPECT_GT(result, (time_t)946684800);
}