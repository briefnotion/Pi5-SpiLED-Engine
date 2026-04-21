#ifndef RENDER_LEDS_HELPER_CPP
#define RENDER_LEDS_HELPER_CPP

#include "render_leds_helper.h"

CRGB::CRGB()
{
}

// cRGB override for passing non varible to varible. 
CRGB::CRGB(char R,char G,char B)
{
  r = R;
  g = G;
  b = B;
}

//Compare two cRGB values.
bool CRGB::operator== (CRGB color)
{
  if ((r == color.r) && (g == color.g) && (b == color.b))
    return true;
  else
    return false;
}

CRGB CRGB::brightness(float Multiplier)
{
  CRGB ret_crgb;

  ret_crgb.r = (int)((float)r * Multiplier);
  ret_crgb.g = (int)((float)g * Multiplier);
  ret_crgb.b = (int)((float)b * Multiplier);

  return ret_crgb;
}

// -------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------

double EFFICIANTCY_TIMER_2::start_to_start_time()
{
  return START_TO_START_TIME;
}

void EFFICIANTCY_TIMER_2::start_timer(double dblCurrent_Time)
{
  START_TO_START_TIME = dblCurrent_Time - TIMER_STARTED;
  TIMER_STARTED = dblCurrent_Time;
}

double EFFICIANTCY_TIMER_2::elapsed_timer_time(double dblCurrent_Time)
{
  return dblCurrent_Time - TIMER_STARTED;
}

double EFFICIANTCY_TIMER_2::elapsed_time(double dblCurrent_Time)
{
  double time_elapsed = dblCurrent_Time - LAST_ASKED_TIME;
  LAST_ASKED_TIME = dblCurrent_Time;
  return time_elapsed;
}

double EFFICIANTCY_TIMER_2::simple_elapsed_time(double dblCurrent_Time)
{
  return dblCurrent_Time - TIMER_STARTED;
}

// ---------------------------------------------------------------------------------------

void STAT_DATA_DOUBLE::set_data(double data)
// Provide minor min max stats over time of resets.
// I real stats ever necessary, then weighted average 
//  routine needed.
{
  DATA = data;
  
  if (set == false)
  {
    set = true;
    MIN = DATA;
    MAX = DATA;
  }
  else if (data < MIN)
  {
    MIN = data;
  }
  else if (data > MAX)
  {
    MAX = data;
  }
}

double STAT_DATA_DOUBLE::get_data()
{
  return DATA;
}

  double STAT_DATA_DOUBLE::get_min()
{
  return MIN;
}

  double STAT_DATA_DOUBLE::get_max()
{
  return MAX;
}

void STAT_DATA_DOUBLE::reset_minmax()
{
  set = false;
  MIN = DATA;
  MAX = DATA;
}

void STAT_DATA_DOUBLE::start_timer(double dblCurrent_Time)
{
  TIMER.start_timer(dblCurrent_Time);
}

void STAT_DATA_DOUBLE::end_timer(double dblCurrent_Time)
{
  set_data(TIMER.simple_elapsed_time(dblCurrent_Time));
}

double STAT_DATA_DOUBLE::start_to_start_time()
{
  return TIMER.start_to_start_time();
}

// ---------------------------------------------------------------------------------------

void FLED_TIME::request_ready_time(unsigned long Ready_Time)
{
  int requested_sleep_time = Ready_Time - now();

  if (requested_sleep_time > 0)
  {
    if (requested_sleep_time < SLEEP_TIME)
    {
      SLEEP_TIME = requested_sleep_time;
    }
  }
  else
  {
    SLEEP_TIME = 0;
  }
}

double FLED_TIME::error()
{
  return ERROR;
}

void FLED_TIME::clear_error()
{
  ERROR_EXIST = false;
}

unsigned long FLED_TIME::now()
{
  // Returns now time in milliseconds.
  // Should be Unsigned Long.
  auto tmeNow = std::chrono::steady_clock::now();
  std::chrono::duration<double> dur = tmeNow - TIME_START;

  double nowtime = dur.count();

  // This error check routine and offset by error should prevent the program from locking up 
  //  while waiting on timing triggers, if the internet decides the system clock needs to change
  //  its time by a significant amount.  The problem is that there are things, such as the graphs,
  //  that, somehow, aren't fooled by this little hack.  Not sure why yet.

  // Check for error
  if ((abs(nowtime - OLD_NOW_TIME)) > ERROR_TOLERANCE)
  {
    ERROR = nowtime - OLD_NOW_TIME;
    ERROR_EXIST = true;
  }
  
  OLD_NOW_TIME = nowtime;
  nowtime = (nowtime - ERROR) * 1000.0 ;
  
  return (unsigned long)nowtime;
}

void FLED_TIME::create()
{
  // Initialize as Start of Program Time.
  TIME_START = std::chrono::steady_clock::now();
}

bool FLED_TIME::setframetime()
{
  CURRENT_FRAME_TIME = now();

  return ERROR_EXIST;
}

double FLED_TIME::tmeFrameElapse()
{
  // Returns, in milliseconds, the amount of time passed since frame time.
  double elapsed = (double)now()- CURRENT_FRAME_TIME;

  return elapsed;
}

unsigned long FLED_TIME::current_frame_time()
{
  return (unsigned long)CURRENT_FRAME_TIME;
}

void FLED_TIME::sleep_till_next_frame()
{
  // just get now to keep things simple
  unsigned long nowtime = now();

  // Measure how much time has passed since the previous time the program was at 
  //  this point and store that value to be displayed in diag.
  CYCLETIME.end_timer(nowtime);
  CYCLETIME.start_timer(nowtime);

  // Reset the the compute timer (stopwatch) and store the value before the program sleeps. 
  COMPUTETIME.end_timer(nowtime);


  if (SLEEP_TIME > 1000 || SLEEP_TIME < 0)
  {
    SLEEP_TIME = 1000;
  }

  // Store Sleep time sleep time.
  PREVSLEEPTIME.start_timer(nowtime);

  // Sleep until the next frame.
  if (SLEEP_TIME > 0 && SLEEP_TIME < 1000 )
  {
    usleep ((1000 * SLEEP_TIME));
  }

  // Store Sleep time wake time.
  PREVSLEEPTIME.end_timer(now());

  // Start Compute Timer cycle.
  COMPUTETIME.start_timer(nowtime);

  // Reset to 1 second
  SLEEP_TIME = 1000;

}
  
// ---------------------------------------------------------------------------------------

bool TIMED_IS_READY::is_set()
{
  if (TRIGGERED_TIME == 0)
  {
    return false;
  }
  else
  {
    return true;
  }
}

void TIMED_IS_READY::set(unsigned long current_time, int delay)
// Prep the TIMED_IS_READY varable
// delay is measured in ms.
{
  TRIGGERED_TIME  = current_time;
  INTREVAL        = delay;
  READY_TIME = current_time + INTREVAL;
}

void TIMED_IS_READY::set(int delay)
// Prep the TIMED_IS_READY varable
//  If current time isn't available
// delay is measured in ms.
{
  TRIGGERED_TIME  = 0;
  INTREVAL        = delay;
}

unsigned long TIMED_IS_READY::get_ready_time()
// Return the time value of when the variable will be ready. 
{
  return READY_TIME;
}

bool TIMED_IS_READY::is_ready(unsigned long current_time)
{
  // Check to see if enough time has passed.
  //  Returns true if interval time has passed.
  //    Resets timer if returned true.
  //  Returns false if time has not elapsed.
  //    Stores last asked time.
  if(current_time >= READY_TIME)
  {
    TRIGGERED_TIME = current_time;
    return true;
  }
  else
  {
    LAST_ASKED_TIME = current_time;
    return false;
  }
}

bool TIMED_IS_READY::is_ready_no_reset(unsigned long current_time)
{
  // Check to see if enough time has passed.
  //  Returns true if interval time has passed.
  //    Does not resets timer if returned true.
  //  Returns false if time has not elapsed.
  //    Stores last asked time.
  if(current_time >= READY_TIME)
  {
    LAST_ASKED_TIME = current_time;
    return true;
  }
  else
  {
    LAST_ASKED_TIME = current_time;
    return false;
  }
}

void TIMED_IS_READY::set_earliest_ready_time(unsigned long current_time)
// Manually set the ready time of the variable. 
// Does not change time if time to set is later than the already set time.
{
  if (current_time < READY_TIME)
  {
    READY_TIME = current_time;
  }
}

#endif