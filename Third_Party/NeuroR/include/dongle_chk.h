#pragma once
/*
Copyright (C) 2021 NRT Dev Team.
All rights reserved.

Unauthorized use is prohibited.
*/
/**
 * @file dongle_chk.h
 */
#if defined(_MSC_VER)
#ifndef NRT
#ifdef DLL_EXPORTS
#define NRT __declspec(dllexport)
#else
#define NRT __declspec(dllimport)
#endif
#endif
#else
#define NRT

#endif

#include <vector>

namespace dongle_chk {

enum class Lineup : int {
  Lite = 0,
  Essential = 1,
  Pro = 2,
};

enum class RuntimeLimitation : int {
  Full = 0,
  Edu = 1,
  Trial = 2,
};

enum class LineupLimitation : int {
  Basic = 1,
  Standard = 2,
  Team = 3,
};

enum class RuntimeLineupLimitation : int {
  Single = 1,
  Double = 2,
  Multi = 3,
};

enum class TargetDevice : int {
  GPU = 0,
  CPU_NPU = 1,
};

enum class AllowedBackendBit : int {
  CPU_NPU = 1 << 0, // 1 (internal name for the CPU/NPU license tier)
  GPU = 1 << 1,      // 2
};

enum class UsableBackend : int {
  All = 1,
};

enum class Addon1 : int {
  ENH = 1,
  GeniCam = 2,
};

enum class RunningTimeLimit : int {
  NoLimit = 0xFF,
};

NRT bool isDongleExist();

class DongleObject {

  static const unsigned char LICMAGIC = 0x7b;

public:
  DongleObject();

  bool fetch_dongle_data();
  void connect_to_dongle();

  long long get_serial_number();
  unsigned long get_expiration_time();

  // Legacy getters (backward compatible, delegating to new fields)
  int get_gui_max_device_count();
  int get_max_user_count();
  int get_license();
  int get_feature_lineup();
  int get_support_model_types();
  int get_trial_date();
  int get_rt_max_device_count();

  // New getters
  int get_lineup();
  int get_runtime_limitation();
  int get_lineup_limitation();
  int get_target_device();
  int get_usable_backend_type();
  int get_addon1();
  int get_max_gpu();
  int get_max_task();
  int get_max_user();
  int get_allowed_backends();
  int get_running_time_limit();

  int get_ud_location();
  int get_ud_industry();
  int get_ud_usertype();
  int get_ud_usage();

  void disconnect();

  ~DongleObject();

  bool set_led(unsigned int flag);
  bool get_conn_flag() { return conn_flag; }

  static DongleObject &get_default_object();

  DongleObject(DongleObject const &) = delete;
  DongleObject &operator=(DongleObject const &) = delete;

private:
  struct PlainLicense;
  bool read_license(PlainLicense &out);
  bool fetch_dongle_data_locked();

  std::vector<unsigned char> protecteddata_buff;
  std::vector<unsigned char> userdata_buff;

  struct internal_handles;
  struct internal_handles *internal;
  bool conn_flag;

  // Dongle information
  long long serial_number;
  long long expiration_time;

  // Protected Data — new structure (22 bytes)
  int pd_lineup;                 // byte 1: Lineup
  int pd_runtime_limitation;     // byte 2: RuntimeLimitation
  int pd_lineup_limitation;      // byte 3: LineupLimitation /
                                 // RuntimeLineupLimitation
  int pd_target_device;          // byte 4: TargetDevice
  int pd_usable_backend_type;    // byte 5: UsableBackend (fixed: always 1/All)
  int pd_addon1;                 // byte 6: Addon1
  int pd_support_model_types;    // bytes 9-12: 4×6bit = 24bit
  int pd_max_gpu;                // byte 14
  int pd_max_task;               // byte 15
  int pd_max_user;               // byte 16
  int pd_allowed_backends;       // bytes 17-18: 2×6bit = 12bit
  int pd_running_time_limit;     // byte 21: unit: hour
  // Legacy compatibility fields (synced from new fields)
  int pd_license;
  int pd_max_num_device;
  int pd_feature_lineup;

  // User Data
  int ud_location;
  int ud_industry;
  int ud_usertype;
  int ud_usage;
};
} // namespace dongle_chk
