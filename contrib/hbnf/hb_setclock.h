/*
 * Local date/time support for FT_SETDATE() and FT_SETTIME().
 * Based on the Harbour implementation by Viktor Szakats.
 */
#include <time.h>

#if defined( HB_OS_UNIX ) && defined( CLOCK_REALTIME ) && \
    defined( _POSIX_C_SOURCE ) && _POSIX_C_SOURCE >= 199506L
#  define HB_NF_POSIX_CLOCK
/* Negative values preserve the corresponding local date or time. */
static HB_BOOL hb_nf_set_local_clock( int iYear, int iMonth, int iDay,
                                     int iHour, int iMinute, int iSecond, int iMillis )
{
   struct timespec ts;
   struct tm local, wanted;
   time_t value;

   if( clock_gettime( CLOCK_REALTIME, &ts ) != 0 ||
       ! localtime_r( &ts.tv_sec, &local ) )
      return HB_FALSE;

   wanted = local;
   if( iYear >= 0 )
   {
      wanted.tm_year = iYear - 1900;
      wanted.tm_mon = iMonth - 1;
      wanted.tm_mday = iDay;
   }
   if( iHour >= 0 )
   {
      wanted.tm_hour = iHour;
      wanted.tm_min = iMinute;
      wanted.tm_sec = iSecond;
      ts.tv_nsec = ( long ) iMillis * 1000000L;
   }
   wanted.tm_isdst = -1;
   value = mktime( &wanted );
   if( value == ( time_t ) -1 || ! localtime_r( &value, &local ) ||
       local.tm_year != wanted.tm_year || local.tm_mon != wanted.tm_mon ||
       local.tm_mday != wanted.tm_mday || local.tm_hour != wanted.tm_hour ||
       local.tm_min != wanted.tm_min || local.tm_sec != wanted.tm_sec )
      return HB_FALSE;
   /* mktime normalizes its argument, so check the requested components too. */
   if( ( iYear >= 0 && ( local.tm_year != iYear - 1900 ||
                         local.tm_mon != iMonth - 1 || local.tm_mday != iDay ) ) ||
       ( iHour >= 0 && ( local.tm_hour != iHour || local.tm_min != iMinute ||
                         local.tm_sec != iSecond ) ) )
      return HB_FALSE;
   ts.tv_sec = value;
   return clock_settime( CLOCK_REALTIME, &ts ) == 0;
}
#endif
