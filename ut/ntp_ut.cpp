#include <gmock/gmock.h>
#include <ctime>
#include <stdint.h>
#include "ntp.h"

// NTP epoch offset: seconds between Jan 1 1900 and Jan 1 1970
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

// Helper: build an NTP object from seconds + fraction
static NTP makeNTP(uint32_t sec, uint32_t frac = 0) {
    uint32_t arr[2] = { sec, frac };
    return NTP(arr);
}

// getUnixEpoch: NTP timestamp -> Unix time
TEST(NTP_UT, getUnixEpoch_UnixEpochOrigin)
{
    // NTP second 2208988800 corresponds to Unix time 0 (Jan 1 1970 00:00:00)
    NTP ntp = makeNTP(NTP_UNIX_OFFSET);
    EXPECT_EQ(ntp.getUnixEpoch(), static_cast<time_t>(0));
}

TEST(NTP_UT, getUnixEpoch_KnownTimestamp)
{
    // Unix time 1000000000 (Sep 9 2001 01:46:40 UTC)
    // NTP equivalent: 1000000000 + 2208988800 = 3208988800
    NTP ntp = makeNTP(3208988800UL);
    EXPECT_EQ(ntp.getUnixEpoch(), static_cast<time_t>(1000000000));
}

TEST(NTP_UT, getUnixEpoch_RecentTimestamp)
{
    // Unix time 1700000000 (Nov 14 2023 22:13:20 UTC)
    uint32_t ntpSec = 1700000000UL + NTP_UNIX_OFFSET;
    NTP ntp = makeNTP(ntpSec);
    EXPECT_EQ(ntp.getUnixEpoch(), static_cast<time_t>(1700000000UL));
}

// getNTPTime: Unix time -> NTP timestamp
TEST(NTP_UT, getNTPTime_UnixEpochOrigin)
{
    // Any NTP object can call getNTPTime (it's const, uses the arg not _ntpTime)
    NTP ntp = makeNTP(NTP_UNIX_OFFSET);
    uint32_t result[2] = { 0xDEAD, 0xBEEF };
    ntp.getNTPTime(static_cast<time_t>(0), result);
    EXPECT_EQ(result[0], NTP_UNIX_OFFSET);
    EXPECT_EQ(result[1], static_cast<uint32_t>(0));
}

TEST(NTP_UT, getNTPTime_KnownTimestamp)
{
    NTP ntp = makeNTP(0);
    uint32_t result[2] = { 0, 0 };
    ntp.getNTPTime(static_cast<time_t>(1000000000), result);
    EXPECT_EQ(result[0], 3208988800UL);
    EXPECT_EQ(result[1], static_cast<uint32_t>(0));
}

// Round-trip: getUnixEpoch o getNTPTime == identity
TEST(NTP_UT, RoundTrip_NTPtoUnixToNTP)
{
    uint32_t original[2] = { 3208988800UL, 0 };
    NTP ntp(original);

    time_t unix = ntp.getUnixEpoch();

    uint32_t recovered[2] = { 0, 0 };
    ntp.getNTPTime(unix, recovered);

    EXPECT_EQ(recovered[0], original[0]);
    EXPECT_EQ(recovered[1], original[1]);
}
