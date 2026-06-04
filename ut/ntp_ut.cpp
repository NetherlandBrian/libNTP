#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// Seconds between NTP epoch (Jan 1 1900) and Unix epoch (Jan 1 1970)
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}

// NTP timestamp at exactly the Unix epoch (Jan 1, 1970 00:00:00 UTC)
// should convert to Unix time 0.
TEST(NTP_UT, NTPOffsetConvertsToUnixEpochZero)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// Verify a well-known Unix timestamp converts correctly in both directions.
// Unix time 1000000000 (Sep 9, 2001 01:46:40 UTC)
TEST(NTP_UT, KnownUnixTimestampForwardConversion)
{
	const time_t knownUnix = 1000000000;
	const uint32_t expectedNTP = (uint32_t)(knownUnix + NTP_UNIX_OFFSET);
	uint32_t ntpTime[2] = { expectedNTP, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(knownUnix, ntp.getUnixEpoch());
}

// Verify getNTPTime writes the correct NTP seconds field and zeroes
// the fractional field.
TEST(NTP_UT, KnownUnixTimestampReverseConversion)
{
	const time_t knownUnix = 1000000000;
	const uint32_t expectedNTP0 = (uint32_t)(knownUnix + NTP_UNIX_OFFSET);
	uint32_t ntpTime[2] = { 0, 0 };
	NTP ntp(ntpTime);
	uint32_t out[2] = { 0xDEAD, 0xBEEF };
	ntp.getNTPTime(knownUnix, out);
	EXPECT_EQ(expectedNTP0, out[0]);
	EXPECT_EQ((uint32_t)0, out[1]);
}

// Full round-trip: NTP -> Unix -> NTP must be lossless for whole seconds.
TEST(NTP_UT, RoundTripNTPtoUnixtoNTP)
{
	const uint32_t originalNTP0 = NTP_UNIX_OFFSET + 500000000UL;
	uint32_t ntpIn[2] = { originalNTP0, 0 };
	NTP ntp(ntpIn);
	time_t unix = ntp.getUnixEpoch();
	uint32_t ntpOut[2] = { 0, 0 };
	ntp.getNTPTime(unix, ntpOut);
	EXPECT_EQ(originalNTP0, ntpOut[0]);
	EXPECT_EQ((uint32_t)0, ntpOut[1]);
}