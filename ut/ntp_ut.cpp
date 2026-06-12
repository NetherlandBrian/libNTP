#include <gmock/gmock.h>
#include <ctime>
#include "ntp.h"

// NTP epoch offset: number of seconds between Jan 1 1900 and Jan 1 1970
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

// getUnixEpoch: converting NTP seconds for Unix epoch (t=0) must yield 0
TEST(NTP_UT, UnixEpochTimeAtZero)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// getUnixEpoch: NTP timestamp for Jan 1 2016 00:00:00 UTC
// Unix time: 1451606400
// NTP time:  1451606400 + 2208988800 = 3660595200
TEST(NTP_UT, UnixEpochTimeJan2016)
{
	const time_t expectedUnix = 1451606400;
	uint32_t ntpTime[2] = { (uint32_t)(expectedUnix + NTP_UNIX_OFFSET), 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(expectedUnix, ntp.getUnixEpoch());
}

// getNTPTime: round-trip — converting a Unix time to NTP and back must be lossless
TEST(NTP_UT, GetNTPTimeRoundTrip)
{
	// Seed with an arbitrary known NTP time
	const time_t unixTime = 1451606400;
	uint32_t seedNtp[2] = { (uint32_t)(unixTime + NTP_UNIX_OFFSET), 0 };
	NTP ntp(seedNtp);

	uint32_t outNtp[2] = { 0, 0 };
	ntp.getNTPTime(unixTime, outNtp);

	EXPECT_EQ(seedNtp[0], outNtp[0]);
	EXPECT_EQ((uint32_t)0, outNtp[1]);
}

// getNTPTime: at Unix epoch 0, NTP seconds must equal NTP_UNIX_OFFSET
TEST(NTP_UT, GetNTPTimeAtUnixZero)
{
	uint32_t seedNtp[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(seedNtp);

	uint32_t outNtp[2] = { 0, 0 };
	ntp.getNTPTime((time_t)0, outNtp);

	EXPECT_EQ(NTP_UNIX_OFFSET, outNtp[0]);
	EXPECT_EQ((uint32_t)0, outNtp[1]);
}