#include <gmock/gmock.h>
#include <ctime>
#include <iostream>
#include <arpa/inet.h>
#include "ntp.h"

using std::cout;
using std::endl;

TEST(NTP_UT, UnixEpochTime)
{
	time_t now;
	now = time(NULL);
	cout << "Time now = " << now << endl;
	EXPECT_TRUE(true);
}

// Jan 1, 2000 00:00:00 UTC:
//   Unix seconds  = 946684800
//   NTP  seconds  = 946684800 + 2208988800 = 3155673600
TEST(NTP_UT, getUnixEpoch_KnownValue)
{
	uint32_t ntpTime[2] = {htonl(3155673600UL), 0};
	NTP ntp(ntpTime);
	EXPECT_EQ(ntp.getUnixEpoch(), (time_t)946684800);
}

TEST(NTP_UT, getUnixEpoch_UnixEpochOrigin)
{
	// Unix time 0 corresponds to NTP seconds 2208988800.
	uint32_t ntpTime[2] = {htonl(2208988800UL), 0};
	NTP ntp(ntpTime);
	EXPECT_EQ(ntp.getUnixEpoch(), (time_t)0);
}

TEST(NTP_UT, getNTPTime_KnownValue)
{
	uint32_t dummy[2] = {0, 0};
	NTP ntp(dummy);

	uint32_t ntpTime[2];
	ntp.getNTPTime((time_t)946684800, ntpTime);

	EXPECT_EQ(ntohl(ntpTime[0]), 3155673600UL);
	EXPECT_EQ(ntpTime[1], 0U);
}

TEST(NTP_UT, roundTrip_NTPToUnixToNTP)
{
	uint32_t original[2] = {htonl(3155673600UL), 0};
	NTP ntp(original);

	time_t unix = ntp.getUnixEpoch();

	uint32_t recovered[2];
	ntp.getNTPTime(unix, recovered);

	EXPECT_EQ(ntohl(recovered[0]), ntohl(original[0]));
	EXPECT_EQ(recovered[1], original[1]);
}

TEST(NTP_UT, roundTrip_UnixToNTPToUnix)
{
	time_t originalUnix = 946684800;

	uint32_t dummy[2] = {0, 0};
	NTP ntp(dummy);

	uint32_t ntpTime[2];
	ntp.getNTPTime(originalUnix, ntpTime);

	NTP ntp2(ntpTime);
	EXPECT_EQ(ntp2.getUnixEpoch(), originalUnix);
}