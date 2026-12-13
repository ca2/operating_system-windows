// Created by camilo on 2024-03-07 ~10:40 <3ThomasBorregaardSorensen!!
#pragma once


#include "acme/platform/trace.h"
#include "acme/_operating_system.h"


namespace acme_windows
{

   class create_process :

      virtual public ::particle
   {
   public:


#ifdef __REACTOS__
      struct { STARTUPINFOW StartupInfo; } m_si{};
#else
      STARTUPINFOEX m_si = {};
#endif
      PROCESS_INFORMATION m_pi = {};
      ::memory m_memoryAttrList;
      bool m_bInteractive = false;
      ::function < ::string() > m_terminalInput;

      // === 2. Create PTY ===
#ifdef __REACTOS__
      void * m_hpcon = nullptr;
#else
      HPCON m_hpcon = NULL;
#endif
      COORD m_coordSize;



      const memsize m_iPipeSize = 16_KiB;

      HANDLE m_hOutRd;
      HANDLE m_hOutWr;
      HANDLE m_hErrRd;
      HANDLE m_hErrWr;
      HANDLE m_hInRd;
      HANDLE m_hInWr;

      //OVERLAPPED m_overlappedOut;
      //OVERLAPPED m_overlappedErr;

      class ::time m_timeStart;;

      SECURITY_ATTRIBUTES m_saAttr = {};
#ifdef __REACTOS__
      void * m_pattrList;
#else
      LPPROC_THREAD_ATTRIBUTE_LIST m_pattrList;
#endif

      ::string m_strCommand;
      ::string m_strPendingCommand;

      string m_strError;

      string m_strOutput;

      ::i32 m_iExitCode;

      DWORD m_dwExitCode2;

      DWORD m_dwCreationFlags;

      ::file::path m_pathWorkingDirectory;
      ::e_display m_edisplay = e_display_none;


      create_process();
      ~create_process();


      SECURITY_ATTRIBUTES* __sa();

      void initialize_stdout();
      void initialize_stderr();

      void initialize_stdin();
      void prepare();

      void set_create_new_console();

      void call_create_process(const ::scoped_string& scopedstr);

      void wait_process(const trace_function& tracefunction, bool bLineTrace = true, const memory_dump_function& memorydumpfunction = nullptr);

      //void _read_task(enum_trace_level etracelevel, const trace_function& tracefunction, ::string * pstrOut, OVERLAPPED * poverlapped);
      //void __read_task(enum_trace_level etracelevel, const trace_function& tracefunction, ::string* pstrOut, const void * p, ::collection::count c);

   };


} // namespace acme_windows

