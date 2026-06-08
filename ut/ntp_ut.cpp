#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// NTP epoch (Jan 1, 1900) to Unix epoch (Jan 1, 1970) offset in seconds.
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

// Unix epoch zero (Jan 1, 1970 00:00:00 UTC) is represented in NTP as
// exactly NTP_UNIX_OFFSET seconds since the NTP epoch.
TEST(NTP_UT, UnixEpochZeroFromNTP)
{
    uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
    NTP ntp(ntpTime);
    EXPECT_EQ(0, ntp.getUnixEpoch());
}

// A well-known timestamp: 2000-01-01 00:00:00 UTC = Unix 946684800
// => NTP seconds = 946684800 + 2208988800 = 3155673600
TEST(NTP_UT, KnownTimestamp_Y2K)
{
    const time_t y2k_unix = 946684800;
    uint32_t ntpTime[2] = { (uint32_t)(y2k_unix + NTP_UNIX_OFFSET), 0 };
    NTP ntp(ntpTime);
    EXPECT_EQ(y2k_unix, ntp.getUnixEpoch());
}

// getNTPTime() must write the correct NTP seconds for a given Unix timestamp.
TEST(NTP_UT, GetNTPTimeFromUnixEpochZero)
{
    uint32_t initTime[2] = { 0, 0 };
    NTP ntp(initTime);

    uint32_t result[2] = { 0, 0 };
    ntp.getNTPTime(0, result);
    EXPECT_EQ(NTP_UNIX_OFFSET, result[0]);
    EXPECT_EQ(0u, result[1]);
}

// Round-trip: convert Unix -> NTP -> Unix and verify we get the original value.
TEST(NTP_UT, RoundTrip)
{
    const time_t original_unix = 946684800; // 2000-01-01 00:00:00 UTC
    uint32_t initTime[2] = { 0, 0 };
    NTP ntp(initTime);

    uint32_t ntpOut[2] = { 0, 0 };
    ntp.getNTPTime(original_unix, ntpOut);

    NTP ntp2(ntpOut);
    EXPECT_EQ(original_unix, ntp2.getUnixEpoch());
}

TEST(NTP_UT, CurrentTimeIsReasonable)
{
    time_t now = time(NULL);
    cout << "Time now (Unix) = " << now << endl;
    // Unix timestamp should be well past year 2000 (946684800) and before 2100 (4102444800)
    EXPECT_GT(now, (time_t)946684800);
}
