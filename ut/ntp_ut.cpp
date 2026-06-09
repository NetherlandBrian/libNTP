#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// NTP epoch offset: seconds between Jan 1 1900 and Jan 1 1970
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}

// Verify getUnixEpoch correctly converts a known NTP timestamp to Unix time.
// NTP timestamp for Unix epoch 0 (1970-01-01 00:00:00 UTC) is NTP_UNIX_OFFSET seconds.
TEST(NTP_UT, GetUnixEpoch_UnixOrigin)
{
	uint32_t ntpTime[2] = {NTP_UNIX_OFFSET, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// A known NTP timestamp: 3913056000 seconds from 1900 = 2024-01-01 00:00:00 UTC
// Unix equivalent: 3913056000 - 2208988800 = 1704067200
TEST(NTP_UT, GetUnixEpoch_KnownDate)
{
	uint32_t ntpTime[2] = {3913056000UL, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)1704067200L, ntp.getUnixEpoch());
}

// Round-trip: getUnixEpoch followed by getNTPTime must recover the original NTP seconds.
TEST(NTP_UT, RoundTrip_NTPtoUnixtoNTP)
{
	uint32_t original[2] = {3913056000UL, 0};
	NTP ntp(original);
	time_t unix = ntp.getUnixEpoch();

	uint32_t recovered[2] = {0, 0};
	ntp.getNTPTime(unix, recovered);

	EXPECT_EQ(original[0], recovered[0]);
	EXPECT_EQ((uint32_t)0, recovered[1]);
}

// getNTPTime with Unix time 0 should produce NTP_UNIX_OFFSET seconds.
TEST(NTP_UT, GetNTPTime_UnixOrigin)
{
	uint32_t dummy[2] = {0, 0};
	NTP ntp(dummy);
	uint32_t ntpOut[2] = {0xDEAD, 0xBEEF};
	ntp.getNTPTime((time_t)0, ntpOut);
	EXPECT_EQ(NTP_UNIX_OFFSET, ntpOut[0]);
	EXPECT_EQ((uint32_t)0, ntpOut[1]);
}