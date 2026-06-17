#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include <arpa/inet.h>
#include "ntp.h"

using std::cout;
using std::endl;

// Seconds between NTP epoch (Jan 1, 1900) and Unix epoch (Jan 1, 1970).
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

// getUnixEpoch() for an NTP timestamp equal to the Unix epoch origin must return 0.
TEST(NTP_UT, GetUnixEpochAtUnixOrigin)
{
	uint32_t ntp[2] = {htonl(NTP_UNIX_OFFSET), 0};
	NTP ntpObj(ntp);
	EXPECT_EQ(ntpObj.getUnixEpoch(), (time_t)0);
}

// getUnixEpoch() for a known timestamp: Mon Feb 29 00:00:00 UTC 2016 = Unix 1456704000.
TEST(NTP_UT, GetUnixEpochKnownTime)
{
	const time_t unix_time = 1456704000;
	uint32_t ntp[2] = {htonl((uint32_t)(unix_time) + NTP_UNIX_OFFSET), 0};
	NTP ntpObj(ntp);
	EXPECT_EQ(ntpObj.getUnixEpoch(), unix_time);
}

// getNTPTime() for Unix epoch origin must produce NTP seconds == NTP_UNIX_OFFSET.
TEST(NTP_UT, GetNTPTimeAtUnixOrigin)
{
	uint32_t dummy[2] = {0, 0};
	NTP ntpObj(dummy);
	uint32_t result[2] = {0xFF, 0xFF};
	ntpObj.getNTPTime((time_t)0, result);
	EXPECT_EQ(result[0], htonl(NTP_UNIX_OFFSET));
	EXPECT_EQ(result[1], (uint32_t)0);
}

// getNTPTime() for a known Unix timestamp must produce the correct NTP representation.
TEST(NTP_UT, GetNTPTimeKnownTime)
{
	const time_t unix_time = 1456704000;
	uint32_t dummy[2] = {0, 0};
	NTP ntpObj(dummy);
	uint32_t result[2] = {0, 0};
	ntpObj.getNTPTime(unix_time, result);
	EXPECT_EQ(result[0], htonl((uint32_t)unix_time + NTP_UNIX_OFFSET));
	EXPECT_EQ(result[1], (uint32_t)0);
}

// Round-trip: Unix time -> NTP representation -> Unix time must be identity.
TEST(NTP_UT, RoundTrip)
{
	const time_t original = 1456704000;
	uint32_t ntp[2] = {htonl((uint32_t)original + NTP_UNIX_OFFSET), 0};
	NTP ntpObj(ntp);

	uint32_t result[2];
	ntpObj.getNTPTime(original, result);

	NTP ntpObj2(result);
	EXPECT_EQ(ntpObj2.getUnixEpoch(), original);
}

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}