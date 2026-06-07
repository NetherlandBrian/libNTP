#include <gmock/gmock.h>
#include "ntp.h"
#include <ctime>
#include <iostream>

using std::cout;
using std::endl;

// NTP epoch offset: seconds between Jan 1, 1900 and Jan 1, 1970
static const uint32_t NTP_UNIX_EPOCH_OFFSET = 2208988800UL;

// NTP timestamp for Unix epoch zero must yield time_t 0.
TEST(NTP_UT, UnixEpochZero)
{
    uint32_t ntpTime[2] = {NTP_UNIX_EPOCH_OFFSET, 0};
    NTP ntp(ntpTime);
    EXPECT_EQ(ntp.getUnixEpoch(), (time_t)0);
}

// A well-known Unix timestamp: Sep 9, 2001 01:46:40 UTC = 1000000000
TEST(NTP_UT, KnownUnixTimestamp)
{
    const uint32_t unixTs = 1000000000UL;
    uint32_t ntpTime[2] = {unixTs + NTP_UNIX_EPOCH_OFFSET, 0};
    NTP ntp(ntpTime);
    EXPECT_EQ((uint32_t)ntp.getUnixEpoch(), unixTs);
}

// getNTPTime must produce an NTP seconds field equal to unixTime + offset.
TEST(NTP_UT, GetNTPTimeSeconds)
{
    uint32_t ntpTime[2] = {NTP_UNIX_EPOCH_OFFSET, 0};
    NTP ntp(ntpTime);

    uint32_t out[2] = {0xDEAD, 0xBEEF};
    ntp.getNTPTime((time_t)0, out);
    EXPECT_EQ(out[0], NTP_UNIX_EPOCH_OFFSET);
    EXPECT_EQ(out[1], (uint32_t)0);
}

// Round-trip: getUnixEpoch -> getNTPTime must reproduce the original NTP seconds.
TEST(NTP_UT, RoundTrip)
{
    const uint32_t originalNtpSec = 3208988800UL; // arbitrary valid NTP timestamp
    uint32_t ntpTime[2] = {originalNtpSec, 0};
    NTP ntp(ntpTime);

    time_t unix = ntp.getUnixEpoch();

    uint32_t out[2];
    ntp.getNTPTime(unix, out);
    EXPECT_EQ(out[0], originalNtpSec);
}
