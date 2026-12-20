/*
 * ft_SetTime()
 *
 * Copyright 2012 Viktor Szakats (vszakats.net/harbour)
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; see the file LICENSE.txt.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301 USA (or visit https://www.gnu.org/licenses/).
 *
 * As a special exception, the Harbour Project gives permission for
 * additional uses of the text contained in its release of Harbour.
 *
 * The exception is that, if you link the Harbour libraries with other
 * files to produce an executable, this does not by itself cause the
 * resulting executable to be covered by the GNU General Public License.
 * Your use of that executable is in no way restricted on account of
 * linking the Harbour library code into it.
 *
 * This exception does not however invalidate any other reasons why
 * the executable file might be covered by the GNU General Public License.
 *
 * This exception applies only to the code released by the Harbour
 * Project under the name Harbour.  If you copy code from other
 * Harbour Project or Free Software Foundation releases into a copy of
 * Harbour, as the General Public License permits, the exception does
 * not apply to the code that you add in this way.  To avoid misleading
 * anyone as to the status of such modified files, you must delete
 * this exception notice from them.
 *
 * If you write modifications of your own for Harbour, it is your choice
 * whether to permit this exception to apply to your modifications.
 * If you do not wish that, delete this exception notice.
 *
 */

/*
 * Author....: Glenn Scott
 * CIS ID....: 71620,1521
 *
 * This is an original work by Glenn Scott and is placed in the
 * public domain.
 *
 * Modification history:
 * ---------------------
 *
 *    Rev 1.3   15 Aug 1991 23:06:08   GLENN
 * Forest Belt proofread/edited/cleaned up doc
 *
 *    Rev 1.2   14 Jun 1991 19:53:00   GLENN
 * Minor edit to file header
 *
 *    Rev 1.1   12 Jun 1991 02:34:58   GLENN
 * Documentation mods: change documented return value form "n" to "l" in
 * accordance with the new return value from ft_int86().
 *
 *    Rev 1.0   01 Apr 1991 01:02:16   GLENN
 * Nanforum Toolkit
 *
 */

#include "hbapi.h"
#include "hbdate.h"
#include "hb_setclock.h"

#if defined( HB_OS_WIN )
#  include <windows.h>
#endif

#if defined( HB_OS_DOS )
#  include <dos.h>
#endif

#if defined( HB_OS_WIN ) || defined( HB_NF_POSIX_CLOCK )
static HB_BOOL hb_nf_parse_clock( const char * sz, HB_SIZE n, int * h, int * m, int * s, int * ms )
{
   HB_SIZE i;
   if( ( n != 5 && n != 8 && n != 11 && n != 12 ) ||
       sz[ 2 ] != ':' || ( n >= 8 && sz[ 5 ] != ':' ) ||
       ( n > 8 && sz[ 8 ] != '.' ) )
      return HB_FALSE;
   for( i = 0; i < n; ++i )
      if( i != 2 && i != 5 && i != 8 && ( sz[ i ] < '0' || sz[ i ] > '9' ) )
         return HB_FALSE;
   *h = ( sz[ 0 ] - '0' ) * 10 + sz[ 1 ] - '0';
   *m = ( sz[ 3 ] - '0' ) * 10 + sz[ 4 ] - '0';
   *s = n >= 8 ? ( sz[ 6 ] - '0' ) * 10 + sz[ 7 ] - '0' : 0;
   *ms = n > 8 ? ( sz[ 9 ] - '0' ) * 100 + ( sz[ 10 ] - '0' ) * 10 : 0;
   if( n == 12 )
      *ms += sz[ 11 ] - '0';
   return *h < 24 && *m < 60 && *s < 60;
}
#endif

HB_FUNC( FT_SETTIME )
{
#if defined( HB_OS_WIN ) || defined( HB_NF_POSIX_CLOCK )
   int h, m, s, ms;
   HB_BOOL valid = HB_TRUE;

   if( HB_ISCHAR( 1 ) )
      valid = hb_nf_parse_clock( hb_parc( 1 ), hb_parclen( 1 ), &h, &m, &s, &ms );
   else
   {
      int year, month, day;
      hb_timeStampGetLocal( &year, &month, &day, &h, &m, &s, &ms );
   }
   if( ! valid )
      hb_retl( HB_FALSE );
#if defined( HB_OS_WIN )
   else
   {
      SYSTEMTIME st;
      GetLocalTime( &st );
      st.wHour = ( WORD ) h;
      st.wMinute = ( WORD ) m;
      st.wSecond = ( WORD ) s;
      st.wMilliseconds = ( WORD ) ms;
      hb_retl( SetLocalTime( &st ) != 0 );
   }
#else
   else
      hb_retl( hb_nf_set_local_clock( -1, 0, 0, h, m, s, ms ) );
#endif
#elif defined( HB_OS_DOS )
   int        iHour, iMinute, iSeconds;
   union REGS regs;

   if( HB_ISCHAR( 1 ) )
   {
      const char * pszTime = hb_parc( 1 );
      HB_SIZE      nLen    = strlen( pszTime );

      if( nLen >= 1 )
         iHour = ( int ) hb_strVal( pszTime, nLen );
      if( nLen >= 4 )
         iMinute = ( int ) hb_strVal( pszTime + 3, nLen - 3 );
      if( nLen >= 7 )
         iSeconds = ( int ) hb_strVal( pszTime + 6, nLen - 6 );
   }
   else
   {
      int iYear, iMonth, iDay, iMillisec;
      hb_timeStampGetLocal( &iYear, &iMonth, &iDay,
                            &iHour, &iMinute, &iSeconds, &iMillisec );
   }

   regs.h.ah = 45;
   regs.h.ch = iHour;
   regs.h.cl = iMinute;
   regs.h.dh = iSeconds;
   HB_DOS_INT86( 0x21, &regs, &regs );

   hb_retl( HB_TRUE );
#else
   hb_retl( HB_FALSE );
#endif
}
