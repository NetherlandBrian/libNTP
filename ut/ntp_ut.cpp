#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// NTP epoch is Jan 1, 1900; Unix epoch is Jan 1, 1970.
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}

// getUnixEpoch() must convert NTP seconds to Unix time by subtracting the
// 70-year offset.  An empty body returns garbage/UB and fails this check.
TEST(NTP_UT, GetUnixEpoch_ConvertsNTPToUnix)
{
	// Unix time 0 == NTP time NTP_UNIX_OFFSET
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(static_cast<time_t>(0), ntp.getUnixEpoch());
}

TEST(NTP_UT, GetUnixEpoch_KnownTimestamp)
{
	// 2000-01-01 00:00:00 UTC == Unix 946684800
	// NTP for the same instant == 946684800 + 2208988800 == 3155673600
	uint32_t ntpTime[2] = { 3155673600UL, 0 };
	NTP ntp(ntpTime);
	EXPECT_EQ(static_cast<time_t>(946684800), ntp.getUnixEpoch());
}

// getNTPTime() must write into the output array.  An empty body leaves ntpTime
// untouched — the values below verify actual writes occurred.
TEST(NTP_UT, GetNTPTime_WritesOutputArray)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);

	uint32_t out[2] = { 0xDEADBEEF, 0xDEADBEEF };
	ntp.getNTPTime(0, out);

	// Unix time 0 should produce NTP seconds == NTP_UNIX_OFFSET
	EXPECT_EQ(NTP_UNIX_OFFSET, out[0]);
	EXPECT_EQ(0u, out[1]);
}

TEST(NTP_UT, GetNTPTime_KnownTimestamp)
{
	uint32_t ntpTime[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpTime);

	// 2000-01-01 00:00:00 UTC == Unix 946684800 == NTP 3155673600
	uint32_t out[2] = { 0, 0 };
	ntp.getNTPTime(946684800, out);

	EXPECT_EQ(3155673600UL, out[0]);
	EXPECT_EQ(0u, out[1]);
}

// Round-trip: NTP -> Unix -> NTP must be lossless for whole-second timestamps.
TEST(NTP_UT, RoundTrip_NTPToUnixToNTP)
{
	uint32_t original[2] = { 3155673600UL, 0 };
	NTP ntp(original);

	time_t unix = ntp.getUnixEpoch();

	uint32_t roundTripped[2] = { 0, 0 };
	ntp.getNTPTime(unix, roundTripped);

	EXPECT_EQ(original[0], roundTripped[0]);
	EXPECT_EQ(original[1], roundTripped[1]);
}
