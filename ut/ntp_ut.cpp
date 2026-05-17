#include <gmock/gmock.h>
#include "ntp.h"
#include <ctime>
#include <iostream>

using std::cout;
using std::endl;

// NTP epoch is Jan 1, 1900; Unix epoch is Jan 1, 1970.
// The fixed offset is 70 years = 2208988800 seconds.
static const uint32_t NTP_UNIX_EPOCH_DIFF = 2208988800U;

// Known reference: Unix timestamp 0 corresponds to NTP seconds 2208988800.
TEST(NTP_UT, UnixEpochZeroRoundtrip)
{
    uint32_t ntpIn[2] = { NTP_UNIX_EPOCH_DIFF, 0 };
    NTP ntp(ntpIn);
    EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// A well-known point in time: 2000-01-01 00:00:00 UTC = Unix 946684800.
// NTP seconds for that instant = 946684800 + 2208988800 = 3155673600.
TEST(NTP_UT, Year2000Timestamp)
{
    const uint32_t y2kUnix = 946684800U;
    uint32_t ntpIn[2] = { y2kUnix + NTP_UNIX_EPOCH_DIFF, 0 };
    NTP ntp(ntpIn);
    EXPECT_EQ((time_t)y2kUnix, ntp.getUnixEpoch());
}

// getNTPTime must invert getUnixEpoch: round-trip must preserve the value.
TEST(NTP_UT, RoundtripNTPtoUnixAndBack)
{
    const uint32_t originalNtpSeconds = 3155673600U; // 2000-01-01 UTC
    uint32_t ntpIn[2] = { originalNtpSeconds, 0 };
    NTP ntp(ntpIn);

    time_t unix = ntp.getUnixEpoch();

    uint32_t ntpOut[2] = { 0, 0 };
    ntp.getNTPTime(unix, ntpOut);

    EXPECT_EQ(originalNtpSeconds, ntpOut[0]);
    EXPECT_EQ(0U, ntpOut[1]);
}

// getNTPTime with a direct Unix timestamp produces the expected NTP seconds.
TEST(NTP_UT, GetNTPTimeFromUnixEpoch)
{
    uint32_t dummy[2] = { 0, 0 };
    NTP ntp(dummy);

    uint32_t ntpOut[2] = { 0, 0 };
    ntp.getNTPTime((time_t)0, ntpOut);

    EXPECT_EQ(NTP_UNIX_EPOCH_DIFF, ntpOut[0]);
    EXPECT_EQ(0U, ntpOut[1]);
}
