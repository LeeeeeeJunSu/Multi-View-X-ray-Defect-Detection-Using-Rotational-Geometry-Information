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

namespace dongle_chk {
	NRT bool isDongleExist();

	class DongleObject {

	public:
		DongleObject();

		void connect_to_dongle();
		bool fetch_dongle_data();
		void disconnect();
		~DongleObject();

		bool get_conn_flag();
		int get_rt_max_device_count();

		DongleObject(DongleObject const&) = delete;
		DongleObject& operator=(DongleObject const&) = delete;

	private:
		struct internal_handles;
		struct internal_handles *internal;
		bool conn_flag;
		int license;	// T/X: number of account, R: 00(PC/EMB), 01(EMB), 02(PC)
		int max_num_device;
	};

}
