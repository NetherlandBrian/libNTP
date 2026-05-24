#include <gmock/gmock.h>
#include <ctime>
#include "ntp.h"

// Seconds between NTP epoch (1900) and Unix epoch (1970)
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

// NTP timestamp for Unix epoch: seconds field = NTP_UNIX_OFFSET, fraction = 0
TEST(NTP_UT, UnixEpochIsZero)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// NTP timestamp for a known point: 2000-01-01 00:00:00 UTC
// Unix: 946684800  NTP: 946684800 + 2208988800 = 3155673600
TEST(NTP_UT, KnownDateConversion)
{
	const time_t jan2000Unix = 946684800;
	const uint32_t jan2000Ntp = 3155673600UL;

	uint32_t ntpTime[2] = { jan2000Ntp, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(jan2000Unix, ntp.getUnixEpoch());
}

// Round-trip: Unix -> NTP -> Unix must be identity
TEST(NTP_UT, RoundTripUnixToNtp)
{
	const time_t original = 946684800; // 2000-01-01 00:00:00 UTC

	// Build NTP object from Unix epoch
	uint32_t ntpTime[2] = { (uint32_t)(original + NTP_UNIX_OFFSET), 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(original, ntp.getUnixEpoch());
}

// getNTPTime must write the correct seconds word and zero the fraction
TEST(NTP_UT, GetNTPTimeSeconds)
{
	uint32_t init[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(init);

	const time_t jan2000Unix = 946684800;
	const uint32_t jan2000Ntp = 3155673600UL;

	uint32_t result[2] = { 0, 0 };
	ntp.getNTPTime(jan2000Unix, result);

	EXPECT_EQ(jan2000Ntp, result[0]);
	EXPECT_EQ(0U, result[1]);
}

// getNTPTime round-trip: Unix time must survive NTP->getUnixEpoch
TEST(NTP_UT, GetNTPTimeRoundTrip)
{
	uint32_t init[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(init);

	const time_t original = 1000000000; // 2001-09-08

	uint32_t ntpOut[2] = { 0, 0 };
	ntp.getNTPTime(original, ntpOut);

	NTP ntp2(ntpOut);
	EXPECT_EQ(original, ntp2.getUnixEpoch());
}