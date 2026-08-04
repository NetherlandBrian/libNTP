#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// NTP epoch for Unix epoch (Jan 1, 1970 00:00:00 UTC) is 2208988800
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}

// getUnixEpoch() must return the correct Unix timestamp by subtracting the
// 70-year NTP-to-Unix offset from the stored NTP seconds field.
TEST(NTP_UT, GetUnixEpoch_ConvertsCorrectly)
{
	// NTP timestamp for Unix epoch (Jan 1, 1970) is exactly NTP_UNIX_OFFSET
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)0, ntp.getUnixEpoch());
}

TEST(NTP_UT, GetUnixEpoch_KnownValue)
{
	// Jan 1, 2000 00:00:00 UTC = Unix 946684800
	// NTP seconds = 946684800 + 2208988800 = 3155673600
	uint32_t ntpTime[2] = { 3155673600UL, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ((time_t)946684800, ntp.getUnixEpoch());
}

// getNTPTime() must populate the output array; leaving it unwritten is silent
// data loss that causes callers to transmit garbage timestamps over the wire.
TEST(NTP_UT, GetNTPTime_ConvertsCorrectly)
{
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);

	uint32_t result[2] = { 0, 0 };
	ntp.getNTPTime((time_t)0, result);

	EXPECT_EQ(NTP_UNIX_OFFSET, result[0]);
	EXPECT_EQ(0U, result[1]);
}

TEST(NTP_UT, GetNTPTime_KnownValue)
{
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);

	// Jan 1, 2000 00:00:00 UTC = Unix 946684800
	uint32_t result[2] = { 0, 0 };
	ntp.getNTPTime((time_t)946684800, result);

	EXPECT_EQ(3155673600UL, result[0]);
	EXPECT_EQ(0U, result[1]);
}

// Round-trip: convert to NTP and back; must recover the original Unix time.
TEST(NTP_UT, RoundTrip_UnixToNTPToUnix)
{
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);

	time_t original = (time_t)1000000000; // Sep 9, 2001
	uint32_t ntpResult[2];
	ntp.getNTPTime(original, ntpResult);

	NTP ntp2(ntpResult);
	EXPECT_EQ(original, ntp2.getUnixEpoch());
}

// Round-trip starting from an NTP timestamp.
TEST(NTP_UT, RoundTrip_NTPToUnixToNTP)
{
	uint32_t ntpTime[2] = { 3155673600UL, 0 }; // Jan 1, 2000
	NTP ntp(ntpTime);

	time_t unix = ntp.getUnixEpoch();

	uint32_t ntpResult[2];
	ntp.getNTPTime(unix, ntpResult);

	EXPECT_EQ(ntpTime[0], ntpResult[0]);
	EXPECT_EQ(ntpTime[1], ntpResult[1]);
}