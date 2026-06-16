#include <gmock/gmock.h>
#include <ctime>
#include "ntp.h"

// NTP epoch offset: seconds between Jan 1, 1900 and Jan 1, 1970
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

TEST(NTP_UT, GetUnixEpoch_AtUnixEpochOrigin)
{
	// NTP timestamp representing Unix epoch 0 (Jan 1 1970 00:00:00 UTC)
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(static_cast<time_t>(0), ntp.getUnixEpoch());
}

TEST(NTP_UT, GetUnixEpoch_Y2K)
{
	// Jan 1 2000 00:00:00 UTC: Unix time = 946684800
	const uint32_t y2kUnix = 946684800UL;
	uint32_t ntpTime[2] = { y2kUnix + NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(static_cast<time_t>(y2kUnix), ntp.getUnixEpoch());
}

TEST(NTP_UT, GetNTPTime_KnownValue)
{
	// getNTPTime should add the NTP/Unix offset to a Unix timestamp
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);

	uint32_t out[2] = { 0, 0 };
	ntp.getNTPTime(static_cast<time_t>(0), out);
	EXPECT_EQ(NTP_UNIX_OFFSET, out[0]);
	EXPECT_EQ(static_cast<uint32_t>(0), out[1]);
}

TEST(NTP_UT, GetNTPTime_RoundTrip)
{
	// Build an NTP object from a known NTP timestamp, convert to Unix,
	// then convert back to NTP and verify round-trip consistency.
	const uint32_t y2kUnix = 946684800UL;
	uint32_t original[2] = { y2kUnix + NTP_UNIX_OFFSET, 0 };
	NTP ntp(original);

	time_t unix = ntp.getUnixEpoch();
	uint32_t roundTrip[2] = { 0, 0 };
	ntp.getNTPTime(unix, roundTrip);

	EXPECT_EQ(original[0], roundTrip[0]);
	EXPECT_EQ(original[1], roundTrip[1]);
}