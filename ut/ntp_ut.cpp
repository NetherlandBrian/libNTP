#include <gmock/gmock.h>
#include "ntp.h"
#include <ctime>
#include <iostream>

using std::cout;
using std::endl;

// NTP seconds from Jan 1 1900 to Jan 1 1970
static const uint32_t NTP_UNIX_DELTA = 2208988800UL;

TEST(NTP_UT, UnixEpochZero)
{
	// NTP representation of Unix epoch 0 (Jan 1 1970 00:00:00 UTC)
	uint32_t ntpTime[2] = {NTP_UNIX_DELTA, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

TEST(NTP_UT, KnownUnixTimestamp)
{
	// Unix timestamp 1000000000 = Sep 9 2001 01:46:40 UTC
	// NTP seconds = 1000000000 + 2208988800 = 3208988800
	uint32_t ntpTime[2] = {3208988800UL, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)1000000000, ntp.getUnixEpoch());
}

TEST(NTP_UT, GetNTPTimeRoundTrip)
{
	// Convert a Unix timestamp to NTP and verify the seconds field
	uint32_t dummy[2] = {0, 0};
	NTP ntp(dummy);

	uint32_t result[2];
	ntp.getNTPTime((time_t)0, result);
	EXPECT_EQ(NTP_UNIX_DELTA, result[0]);
	EXPECT_EQ(0u, result[1]);

	ntp.getNTPTime((time_t)1000000000, result);
	EXPECT_EQ(3208988800UL, result[0]);
	EXPECT_EQ(0u, result[1]);
}

TEST(NTP_UT, CurrentTimeIsReasonable)
{
	time_t now = time(NULL);
	cout << "Time now = " << now << endl;
	// Sanity: current Unix time must be after Jan 1 2000 (946684800)
	EXPECT_GT(now, (time_t)946684800);
}