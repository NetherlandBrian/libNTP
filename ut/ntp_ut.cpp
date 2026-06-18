#include <gmock/gmock.h>
#include "ntp.h"
#include <ctime>

// NTP epoch starts Jan 1, 1900; Unix epoch starts Jan 1, 1970.
// Difference: 70 years = 2208988800 seconds.
static const uint32_t NTP_TO_UNIX_OFFSET = 2208988800UL;

// Construct an NTP object from a known NTP seconds value.
static NTP makeNTP(uint32_t ntpSec, uint32_t ntpFrac = 0)
{
	uint32_t t[2] = { ntpSec, ntpFrac };
	return NTP(t);
}

// getUnixEpoch: NTP seconds minus the 70-year offset must equal Unix time.
TEST(NTP_UT, GetUnixEpoch_KnownValue)
{
	// NTP seconds for Unix epoch Jan 1, 1970 00:00:00 UTC = 2208988800
	uint32_t ntpSeconds = NTP_TO_UNIX_OFFSET; // corresponds to Unix time 0
	NTP ntp = makeNTP(ntpSeconds);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

TEST(NTP_UT, GetUnixEpoch_CurrentEra)
{
	// Pick a well-known Unix timestamp: 2000-01-01 00:00:00 UTC = 946684800
	time_t expected = 946684800;
	uint32_t ntpSec = (uint32_t)(expected + NTP_TO_UNIX_OFFSET);
	NTP ntp = makeNTP(ntpSec);
	EXPECT_EQ(expected, ntp.getUnixEpoch());
}

// getNTPTime: round-trip through getNTPTime -> getUnixEpoch must be identity.
TEST(NTP_UT, GetNTPTime_RoundTrip)
{
	time_t original = 946684800; // 2000-01-01 00:00:00 UTC
	uint32_t ntpBuf[2] = {0, 0};
	// Construct with arbitrary initial value; we only care about getNTPTime output.
	uint32_t init[2] = {0, 0};
	NTP ntp(init);
	ntp.getNTPTime(original, ntpBuf);

	// ntpBuf[0] must equal Unix time + offset
	EXPECT_EQ((uint32_t)(original + NTP_TO_UNIX_OFFSET), ntpBuf[0]);
	EXPECT_EQ((uint32_t)0, ntpBuf[1]);

	// And converting back must recover the original Unix time
	NTP ntp2 = makeNTP(ntpBuf[0], ntpBuf[1]);
	EXPECT_EQ(original, ntp2.getUnixEpoch());
}

TEST(NTP_UT, GetNTPTime_UnixEpoch)
{
	time_t unixEpoch = 0;
	uint32_t ntpBuf[2] = {0, 0};
	uint32_t init[2] = {0, 0};
	NTP ntp(init);
	ntp.getNTPTime(unixEpoch, ntpBuf);
	EXPECT_EQ(NTP_TO_UNIX_OFFSET, ntpBuf[0]);
	EXPECT_EQ((uint32_t)0, ntpBuf[1]);
}