#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include "ntp.h"

using std::cout;
using std::endl;

// NTP epoch is Jan 1, 1900; Unix epoch is Jan 1, 1970.
// Difference: 2208988800 seconds (70 years, including 17 leap years).
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}

// getUnixEpoch must subtract the 70-year offset from the stored NTP seconds.
// Trigger: constructing NTP with ntpTime[0] = NTP_UNIX_OFFSET yields Unix epoch 0.
TEST(NTP_UT, GetUnixEpoch_AtUnixEpochOrigin)
{
	uint32_t ntpTime[2] = {NTP_UNIX_OFFSET, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ(ntp.getUnixEpoch(), static_cast<time_t>(0));
}

// A known NTP timestamp for 2024-01-01 00:00:00 UTC is 3913382400.
// The corresponding Unix time is 3913382400 - 2208988800 = 1704393600.
TEST(NTP_UT, GetUnixEpoch_KnownTimestamp)
{
	uint32_t ntpTime[2] = {3913382400UL, 0};
	NTP ntp(ntpTime);
	EXPECT_EQ(ntp.getUnixEpoch(), static_cast<time_t>(1704393600));
}

// getNTPTime must add the 70-year offset to the Unix timestamp.
// Passing Unix epoch 0 must produce ntpTime[0] == NTP_UNIX_OFFSET.
TEST(NTP_UT, GetNTPTime_AtUnixEpochOrigin)
{
	uint32_t ntpTime[2] = {0, 0};
	NTP ntp(ntpTime);
	uint32_t result[2] = {0, 0};
	ntp.getNTPTime(static_cast<time_t>(0), result);
	EXPECT_EQ(result[0], NTP_UNIX_OFFSET);
	EXPECT_EQ(result[1], static_cast<uint32_t>(0));
}

// Round-trip: convert NTP->Unix->NTP and verify the value is preserved.
TEST(NTP_UT, RoundTrip_NTPToUnixToNTP)
{
	uint32_t ntpTime[2] = {3913382400UL, 0};
	NTP ntp(ntpTime);
	time_t unix = ntp.getUnixEpoch();
	uint32_t result[2] = {0, 0};
	ntp.getNTPTime(unix, result);
	EXPECT_EQ(result[0], ntpTime[0]);
	EXPECT_EQ(result[1], static_cast<uint32_t>(0));
}

// getUnixEpoch must not return a non-deterministic or garbage value.
// With an empty body the function had UB (no return) — this test would have
// been flaky/wrong before the fix.
TEST(NTP_UT, GetUnixEpoch_IsDeterministic)
{
	uint32_t ntpTime[2] = {3786825600UL, 0}; // 2020-01-01 00:00:00 UTC in NTP
	NTP ntp1(ntpTime);
	NTP ntp2(ntpTime);
	EXPECT_EQ(ntp1.getUnixEpoch(), ntp2.getUnixEpoch());
}
