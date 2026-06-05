#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "ntp.h"
#include <ctime>
#include <iostream>

using std::cout;
using std::endl;

// NTP epoch (Jan 1 1900) expressed as NTP seconds corresponds to Unix epoch 0
TEST(NTP_UT, NTPOffsetMapsToUnixEpochZero)
{
	// 2208988800 NTP seconds == Unix epoch 0 (Jan 1 1970 00:00:00 UTC)
	uint32_t ntpTime[2] = {2208988800UL, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// Known reference: one billion Unix seconds (Sep 9 2001 01:46:40 UTC)
TEST(NTP_UT, KnownUnixTimestampForward)
{
	uint32_t ntpSeconds = 2208988800UL + 1000000000UL;
	uint32_t ntpTime[2] = {ntpSeconds, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)1000000000, ntp.getUnixEpoch());
}

// getNTPTime(0) must produce exactly 2208988800 in ntpTime[0]
TEST(NTP_UT, GetNTPTimeFromUnixEpochZero)
{
	uint32_t ntpTime[2] = {0, 0};
	NTP ntp(ntpTime);
	uint32_t out[2] = {0, 0};
	ntp.getNTPTime((time_t)0, out);
	EXPECT_EQ(2208988800UL, out[0]);
	EXPECT_EQ(0U, out[1]);
}

// Full NTP -> Unix -> NTP round-trip must be lossless for the seconds field
TEST(NTP_UT, RoundtripNTPtoUnixAndBack)
{
	uint32_t original[2] = {3709958400UL, 0}; // Jan 1 2017 00:00:00 UTC
	NTP ntp(original);
	time_t unix = ntp.getUnixEpoch();
	uint32_t recovered[2] = {0, 0};
	ntp.getNTPTime(unix, recovered);
	EXPECT_EQ(original[0], recovered[0]);
	EXPECT_EQ(0U, recovered[1]);
}