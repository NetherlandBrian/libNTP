#include <gmock/gmock.h>
#include "ntp.h"
#include <ctime>

// NTP timestamp for Unix epoch (Jan 1, 1970 00:00:00 UTC):
// seconds = 2208988800 (the NTP-to-Unix offset itself), fraction = 0
// getUnixEpoch() should return 0.
TEST(NTP_UT, UnixEpochTime)
{
	uint32_t ntpTime[2] = {2208988800UL, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

// NTP timestamp for Jan 1, 2000 00:00:00 UTC:
// seconds since NTP epoch = 2208988800 + 946684800 = 3155673600
// Unix time = 946684800
TEST(NTP_UT, Year2000)
{
	uint32_t ntpTime[2] = {3155673600UL, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)946684800, ntp.getUnixEpoch());
}

// Round-trip: getNTPTime -> getUnixEpoch should recover the original Unix time.
TEST(NTP_UT, RoundTrip)
{
	uint32_t ntpTime[2] = {0, 0};
	NTP ntp(ntpTime);

	time_t original = 1000000000; // Sep 9, 2001
	uint32_t converted[2];
	ntp.getNTPTime(original, converted);

	NTP ntp2(converted);
	EXPECT_EQ(original, ntp2.getUnixEpoch());
}

// getNTPTime: Unix time 0 should produce NTP seconds = 2208988800, fraction = 0.
TEST(NTP_UT, GetNTPTimeAtUnixEpoch)
{
	uint32_t ntpTime[2] = {0, 0};
	NTP ntp(ntpTime);

	uint32_t result[2];
	ntp.getNTPTime((time_t)0, result);
	EXPECT_EQ(2208988800UL, result[0]);
	EXPECT_EQ(0U, result[1]);
}