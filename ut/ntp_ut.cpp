#include <gmock/gmock.h>
#include "ntp.h"
#include <ctime>
#include <iostream>

using std::cout;
using std::endl;

static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

// getUnixEpoch: converting a known NTP timestamp must yield the correct Unix time
TEST(NTP_UT, GetUnixEpoch_KnownValue)
{
	// NTP timestamp for Unix epoch 0 is exactly NTP_UNIX_OFFSET
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(ntp.getUnixEpoch(), static_cast<time_t>(0));
}

TEST(NTP_UT, GetUnixEpoch_RecentTime)
{
	// Unix time 1000000000 (Sep 9 2001) = NTP 3208988800
	uint32_t ntpTime[2] = { 3208988800UL, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(ntp.getUnixEpoch(), static_cast<time_t>(1000000000));
}

// getNTPTime: converting a Unix timestamp back to NTP must round-trip correctly
TEST(NTP_UT, GetNTPTime_KnownValue)
{
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);
	uint32_t result[2] = { 0, 0 };
	ntp.getNTPTime(static_cast<time_t>(0), result);
	EXPECT_EQ(result[0], NTP_UNIX_OFFSET);
	EXPECT_EQ(result[1], static_cast<uint32_t>(0));
}

TEST(NTP_UT, GetNTPTime_RecentTime)
{
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);
	uint32_t result[2] = { 0, 0 };
	ntp.getNTPTime(static_cast<time_t>(1000000000), result);
	EXPECT_EQ(result[0], 3208988800UL);
}

// Round-trip: getUnixEpoch -> getNTPTime -> getUnixEpoch must be identity
TEST(NTP_UT, RoundTrip)
{
	time_t now = time(NULL);
	uint32_t ntpNow[2] = { static_cast<uint32_t>(now) + NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpNow);
	time_t unix = ntp.getUnixEpoch();

	uint32_t ntpResult[2] = { 0, 0 };
	ntp.getNTPTime(unix, ntpResult);

	NTP ntp2(ntpResult);
	EXPECT_EQ(ntp2.getUnixEpoch(), unix);
}

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}