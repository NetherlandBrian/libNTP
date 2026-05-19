#include <gmock/gmock.h>
#include "ntp.h"
#include <ctime>

// NTP epoch offset: 70 years (1900-01-01 to 1970-01-01) = 2208988800 seconds
static const uint32_t NTP_UNIX_DELTA = 2208988800UL;

TEST(NTP_UT, UnixEpochAtUnixOrigin)
{
	// NTP time for Unix epoch origin (1970-01-01 00:00:00) is exactly NTP_UNIX_DELTA
	uint32_t ntpTime[2] = { NTP_UNIX_DELTA, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

TEST(NTP_UT, UnixEpochKnownValue)
{
	// 2000-01-01 00:00:00 UTC
	// Unix: 946684800
	// NTP:  946684800 + 2208988800 = 3155673600
	uint32_t ntpTime[2] = { 3155673600UL, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)946684800, ntp.getUnixEpoch());
}

TEST(NTP_UT, GetNTPTimeRoundTrip)
{
	// Construct from a known NTP time, convert to NTP and verify round-trip
	uint32_t ntpTime[2] = { 3155673600UL, 0 };
	NTP ntp(ntpTime);

	time_t unix = ntp.getUnixEpoch();
	uint32_t outNtp[2] = { 0, 0 };
	ntp.getNTPTime(unix, outNtp);

	EXPECT_EQ(3155673600UL, outNtp[0]);
	EXPECT_EQ(0U, outNtp[1]);
}

TEST(NTP_UT, GetNTPTimeFromUnixOrigin)
{
	// Converting Unix time 0 should produce NTP_UNIX_DELTA in outNtp[0]
	uint32_t ntpTime[2] = { NTP_UNIX_DELTA, 0 };
	NTP ntp(ntpTime);

	uint32_t outNtp[2] = { 0, 0 };
	ntp.getNTPTime((time_t)0, outNtp);

	EXPECT_EQ(NTP_UNIX_DELTA, outNtp[0]);
	EXPECT_EQ(0U, outNtp[1]);
}