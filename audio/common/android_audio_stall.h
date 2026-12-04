/*  RetroArch - A frontend for libretro.
 *
 *  RetroArch is free software: you can redistribute it and/or modify it under the terms
 *  of the GNU General Public License as published by the Free Software Found-
 *  ation, either version 3 of the License, or (at your option) any later version.
 *
 *  RetroArch is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
 *  without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
 *  PURPOSE.  See the GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License along with RetroArch.
 *  If not, see <http://www.gnu.org/licenses/>.
 */

/* Notices an output that has stopped playing without reporting an error:
 * its queue stays full and the device clock stands still. The driver
 * then asks the frontend to reopen it. */

#ifndef __ANDROID_AUDIO_STALL_H
#define __ANDROID_AUDIO_STALL_H

#include <stddef.h>
#include <boolean.h>
#include <libretro.h>

/* How long a full queue may go undrained */
#define AUDIO_STALL_REOPEN_US 2000000
/* A longer silence between two looks means nobody was watching (the app
 * was away or busy), so the count starts again */
#define AUDIO_STALL_GAP_US    1000000

typedef struct audio_stall
{
   retro_time_t since;
   retro_time_t seen;
   size_t consumed;
} audio_stall_t;

static void audio_stall_reset(audio_stall_t *st)
{
   st->since = 0;
}

/* Call whenever the queue is looked at while the stream should be
 * playing. True once per stall that has lasted AUDIO_STALL_REOPEN_US,
 * and again each time it lasts that long once more. */
static bool audio_stall_check(audio_stall_t *st, retro_time_t now,
      bool full, size_t consumed)
{
   if (!full)
   {
      st->since = 0;
      return false;
   }
   if (     !st->since
         || consumed != st->consumed
         || now - st->seen > AUDIO_STALL_GAP_US)
   {
      st->since    = now;
      st->seen     = now;
      st->consumed = consumed;
      return false;
   }
   st->seen = now;
   if (now - st->since < AUDIO_STALL_REOPEN_US)
      return false;
   st->since = now;
   return true;
}

#endif
