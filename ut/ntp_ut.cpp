#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// NTP epoch starts Jan 1, 1900; Unix epoch starts Jan 1, 1970 — 70-year offset
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}

// getUnixEpoch() must subtract the 70-year NTP-to-Unix offset
TEST(NTP_UT, GetUnixEpoch_ReturnsCorrectTime)
{
	// NTP timestamp for Unix epoch (Jan 1, 1970 00:00:00 UTC)
	// = NTP_UNIX_OFFSET seconds since Jan 1, 1900
	uint32_t ntpTime[2] = {NTP_UNIX_OFFSET, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ(ntp.getUnixEpoch(), (time_t)0);
}

TEST(NTP_UT, GetUnixEpoch_KnownTimestamp)
{
	// Jan 1, 2000 00:00:00 UTC = Unix time 946684800
	// NTP time = 946684800 + 2208988800 = 3155673600
	uint32_t ntpTime[2] = {3155673600UL, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ(ntp.getUnixEpoch(), (time_t)946684800);
}

// getNTPTime() must add the 70-year offset and write both output words
TEST(NTP_UT, GetNTPTime_ReturnsCorrectSeconds)
{
	uint32_t initTime[2] = {NTP_UNIX_OFFSET, 0};
	NTP ntp(initTime);

	uint32_t result[2] = {0, 0};
	// Unix epoch (0) should map to NTP_UNIX_OFFSET
	ntp.getNTPTime((time_t)0, result);
	EXPECT_EQ(result[0], NTP_UNIX_OFFSET);
	EXPECT_EQ(result[1], (uint32_t)0);
}

TEST(NTP_UT, GetNTPTime_KnownTimestamp)
{
	uint32_t initTime[2] = {0, 0};
	NTP ntp(initTime);

	uint32_t result[2] = {0, 0};
	// Jan 1, 2000 = Unix 946684800 -> NTP 3155673600
	ntp.getNTPTime((time_t)946684800, result);
	EXPECT_EQ(result[0], 3155673600UL);
	EXPECT_EQ(result[1], (uint32_t)0);
}

// Round-trip: NTP -> Unix -> NTP must be lossless for the seconds field
TEST(NTP_UT, RoundTrip_NTPToUnixToNTP)
{
	uint32_t original[2] = {3155673600UL, 0};
	NTP ntp(original);

	time_t unix = ntp.getUnixEpoch();
	uint32_t restored[2] = {0, 0};
	ntp.getNTPTime(unix, restored);

	EXPECT_EQ(restored[0], original[0]);
}

// Round-trip: Unix -> NTP -> Unix must be lossless
TEST(NTP_UT, RoundTrip_UnixToNTPToUnix)
{
	time_t startUnix = 1000000000; // Sep 9, 2001
	uint32_t ntpTime[2] = {(uint32_t)(startUnix + NTP_UNIX_OFFSET), 0};
	NTP ntp(ntpTime);

	uint32_t converted[2] = {0, 0};
	ntp.getNTPTime(startUnix, converted);

	NTP ntp2(converted);
	EXPECT_EQ(ntp2.getUnixEpoch(), startUnix);
}