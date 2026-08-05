#include <gmock/gmock.h>
#include "ntp.h"
#include <ctime>
#include <iostream>

using std::cout;
using std::endl;

// NTP epoch offset: 70 years in seconds (Jan 1, 1900 -> Jan 1, 1970)
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}

// getUnixEpoch() must subtract the 70-year NTP offset from the stored NTP seconds.
// An empty body is UB (missing return) and would return garbage instead of the correct time.
TEST(NTP_UT, GetUnixEpoch_ConvertsNTPToUnix)
{
	// Unix epoch 0 corresponds to NTP seconds = NTP_UNIX_OFFSET
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

TEST(NTP_UT, GetUnixEpoch_KnownTimestamp)
{
	// Unix time 1000000000 (Sep 9, 2001 01:46:40 UTC)
	// Corresponding NTP seconds = 1000000000 + 2208988800 = 3208988800
	uint32_t ntpTime[2] = { 3208988800UL, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)1000000000, ntp.getUnixEpoch());
}

// getNTPTime() must write the converted NTP timestamp into the output array.
// An empty body silently leaves the array uninitialized — data loss for callers.
TEST(NTP_UT, GetNTPTime_ConvertsUnixToNTP)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);

	uint32_t result[2] = { 0, 0 };
	ntp.getNTPTime((time_t)0, result);

	EXPECT_EQ(NTP_UNIX_OFFSET, result[0]);
	EXPECT_EQ(0u, result[1]);
}

TEST(NTP_UT, GetNTPTime_KnownTimestamp)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);

	uint32_t result[2] = { 0, 0 };
	ntp.getNTPTime((time_t)1000000000, result);

	EXPECT_EQ(3208988800UL, result[0]);
	EXPECT_EQ(0u, result[1]);
}

// Round-trip: converting NTP -> Unix -> NTP should recover the original seconds value.
TEST(NTP_UT, RoundTrip_NTPToUnixToNTP)
{
	uint32_t original[2] = { 3735928559UL, 0 };
	NTP ntp(original);

	time_t unix = ntp.getUnixEpoch();

	uint32_t recovered[2] = { 0, 0 };
	ntp.getNTPTime(unix, recovered);

	EXPECT_EQ(original[0], recovered[0]);
}
