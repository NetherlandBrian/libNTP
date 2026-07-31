#include <gmock/gmock.h>
#include <ctime>
#include <iostream>

#include "ntp.h"

using std::cout;
using std::endl;

// NTP epoch is Jan 1, 1900; Unix epoch is Jan 1, 1970 (70-year difference).
static const uint32_t NTP_UNIX_OFFSET = 2208988800UL;

// Construct an NTP object from seconds and fraction fields.
static NTP makeNTP(uint32_t seconds, uint32_t fraction)
{
	uint32_t arr[2] = { seconds, fraction };
	return NTP(arr);
}

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}

// getUnixEpoch() must subtract the 70-year NTP-to-Unix offset.
TEST(NTP_UT, GetUnixEpoch_KnownTimestamp)
{
	// NTP timestamp for Unix time 0 (Jan 1, 1970 00:00:00 UTC)
	// NTP seconds = 0 + 2208988800
	uint32_t ntpArr[2] = { NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpArr);
	EXPECT_EQ(ntp.getUnixEpoch(), static_cast<time_t>(0));
}

// getUnixEpoch() for a real timestamp: 2024-01-01 00:00:00 UTC = Unix 1704067200
TEST(NTP_UT, GetUnixEpoch_2024Timestamp)
{
	const time_t unixTs = 1704067200;
	uint32_t ntpArr[2] = { static_cast<uint32_t>(unixTs) + NTP_UNIX_OFFSET, 0 };
	NTP ntp(ntpArr);
	EXPECT_EQ(ntp.getUnixEpoch(), unixTs);
}

// getNTPTime() must write correct NTP seconds into ntpTime[0] and zero into ntpTime[1].
TEST(NTP_UT, GetNTPTime_KnownTimestamp)
{
	// Use Unix time 0 — expected NTP seconds = NTP_UNIX_OFFSET, fraction = 0.
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);

	uint32_t result[2] = { 0xDEAD, 0xBEEF };
	ntp.getNTPTime(static_cast<time_t>(0), result);

	EXPECT_EQ(result[0], NTP_UNIX_OFFSET);
	EXPECT_EQ(result[1], static_cast<uint32_t>(0));
}

// getNTPTime() for a real timestamp.
TEST(NTP_UT, GetNTPTime_2024Timestamp)
{
	const time_t unixTs = 1704067200;
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);

	uint32_t result[2] = { 0, 0 };
	ntp.getNTPTime(unixTs, result);

	EXPECT_EQ(result[0], static_cast<uint32_t>(unixTs) + NTP_UNIX_OFFSET);
	EXPECT_EQ(result[1], static_cast<uint32_t>(0));
}

// Round-trip: construct NTP from timestamp, convert to Unix, convert back to NTP.
TEST(NTP_UT, RoundTrip_NTPtoUnixtoNTP)
{
	const time_t unixTs = 1704067200;
	uint32_t ntpArr[2] = { static_cast<uint32_t>(unixTs) + NTP_UNIX_OFFSET, 12345 };
	NTP ntp(ntpArr);

	// Convert to Unix.
	time_t recovered = ntp.getUnixEpoch();
	EXPECT_EQ(recovered, unixTs);

	// Convert back to NTP.
	uint32_t result[2] = { 0, 0 };
	ntp.getNTPTime(recovered, result);
	EXPECT_EQ(result[0], ntpArr[0]);
	// Fraction cannot survive the round-trip (time_t has no sub-second precision).
	EXPECT_EQ(result[1], static_cast<uint32_t>(0));
}

// getNTPTime() must not leave output array uninitialized.
TEST(NTP_UT, GetNTPTime_OutputNotUninitialized)
{
	uint32_t dummy[2] = { 0, 0 };
	NTP ntp(dummy);

	uint32_t sentinel[2] = { 0xFFFFFFFF, 0xFFFFFFFF };
	ntp.getNTPTime(static_cast<time_t>(1000), sentinel);

	// Both fields must have been written.
	EXPECT_NE(sentinel[0], static_cast<uint32_t>(0xFFFFFFFF));
	EXPECT_EQ(sentinel[1], static_cast<uint32_t>(0));
}
