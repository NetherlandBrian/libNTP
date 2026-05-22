#include <gmock/gmock.h>
#include <ctime>
#include "ntp.h"

// NTP epoch is Jan 1, 1900; Unix epoch is Jan 1, 1970.
// The offset between them is 2208988800 seconds (25567 days).
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

// getUnixEpoch: NTP seconds at Unix epoch (t=0) should yield 0.
TEST(NTP_UT, GetUnixEpoch_AtUnixEpoch)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// getUnixEpoch: arbitrary known offset.
TEST(NTP_UT, GetUnixEpoch_KnownOffset)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET + 1000, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)1000, ntp.getUnixEpoch());
}

// getNTPTime: Unix epoch t=0 should produce NTP seconds = NTP_UNIX_OFFSET, fraction = 0.
TEST(NTP_UT, GetNTPTime_AtUnixEpoch)
{
	uint32_t init[2] = { 0, 0 };
	NTP ntp(init);
	uint32_t ntpOut[2] = { 0, 0 };
	ntp.getNTPTime((time_t)0, ntpOut);
	EXPECT_EQ(NTP_UNIX_OFFSET, ntpOut[0]);
	EXPECT_EQ((uint32_t)0, ntpOut[1]);
}

// getNTPTime: arbitrary known Unix time.
TEST(NTP_UT, GetNTPTime_KnownOffset)
{
	uint32_t init[2] = { 0, 0 };
	NTP ntp(init);
	uint32_t ntpOut[2] = { 0, 0 };
	ntp.getNTPTime((time_t)1000, ntpOut);
	EXPECT_EQ(NTP_UNIX_OFFSET + 1000, ntpOut[0]);
	EXPECT_EQ((uint32_t)0, ntpOut[1]);
}

// Round-trip: getUnixEpoch -> getNTPTime -> getUnixEpoch should be identity.
TEST(NTP_UT, RoundTrip)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET + 86400, 0 };
	NTP ntp(ntpTime);

	time_t unix = ntp.getUnixEpoch();

	uint32_t ntpOut[2] = { 0, 0 };
	ntp.getNTPTime(unix, ntpOut);

	EXPECT_EQ(ntpTime[0], ntpOut[0]);
	EXPECT_EQ(ntpTime[1], ntpOut[1]);
}