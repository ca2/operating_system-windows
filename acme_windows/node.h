//
// Created by camilo on 21/01/2021. <33TBS!!
//
//
// Created by camilo on 21/01/2021. <3-<3ThomasBS!!
//
#pragma once



#include "acme_windows_common/node.h"
#include "acme/prototype/collection/numeric_array.h"
#include "acme/_operating_system.h"


namespace acme_windows
{

   class unique_handle;

   class CLASS_DECL_ACME_WINDOWS node :
      virtual public ::acme_windows_common::node
   {
   public:


      ::file::path            m_strTimeFolder;
      ::file::path            m_strNetSeedFolder;

      ::file::path            m_strCommonAppData;
      ::file::path            m_strAppData;
      ::file::path            m_strPrograms;
      ::file::path            m_strCommonPrograms;
      ::pointer<::operating_system::summary> m_poperatingsystemsummary;

      OSVERSIONINFO m_osversioninfo;



      node();
      ~node() override;


      void initialize(::particle * pparticle) override;

      //virtual ::string dir_root() override;

      //virtual ::file::path get_memory_map_base_folder_path() const override;

      //virtual ::file::path home() override;

      //virtual ::file::path program_data() override;

      //virtual ::file::path roaming() override;


      //void call_async(const ::scoped_string & scopedstrPath, const ::scoped_string & scopedstrParam, const ::scoped_string & scopedstrDir, ::e_display edisplay, bool bPrivileged, ::u32* puiPid = nullptr) override;


      //void initialize_integration();


      void detached_command(const ::scoped_string& scopedstrCommand, const ::file::path& pathLog) override;


      void shell_open(const ::file::path & path, const ::scoped_string & scopedstrParams = "", const ::file::path & pathFolder = "") override;



      //bool dark_mode() const override;
      void defer_add_to_system_recent_file_list(const ::file::path& pathRecentFile) override;


      ::file::path get_default_base_integration_folder() override;

      //virtual ::color::color reinterpreted_windows_darkness_background_color();


      //void fetch_user_color() override;


      virtual void install_crash_dump_reporting(const ::scoped_string & scopedstrModuleNameWithTheExeExtension) override;



      void reboot() override;

      virtual platform_char ** get_envp(wcsdup_array & a);


      //virtual void datetime_to_filetime(file_time_t* pFileTime, const ::earth::time& time) override;


      //virtual ::e_status ::windows::last_error_status(DWORD dwLastError);


      virtual ::e_status ExitCode_to_status(DWORD dwExitCode);


      virtual string audio_get_default_implementation_name() override;


      ::process_identifier create_process(const ::scoped_string & scopedstrCommandLine) override;


      void run_silent(const ::scoped_string & scopedstrFunct, const ::scoped_string & scopedstrstrParams) override;


      ::file::path_array_base process_identifier_modules_paths(::process_identifier processidentifier) override;

      
      //::file::path_array_base modules_paths() override;


      bool load_modules_diff(string_array_base & straOld, string_array_base & straNew, const ::scoped_string & scopedstrExceptDir) override;


      ::process_identifier_array module_path_processes_identifiers(const ::scoped_string & scopedstrModulePath, bool bModuleNameIsPropertyFormatted) override;

      ::file::path process_identifier_module_path(::process_identifier processidentifier) override;

      ////bool is_shared_library_busy(::process_identifier processidentifier, const string_array_base & stra) override;

      ////bool is_shared_library_busy(const string_array_base & stra) override;
      //bool node::is_shared_library_busy(::process_identifier processidentifier, const string_array_base & stra)
      //{

      //   process_modules

      //      straSuffix.surround("\\");

      //   return ::windows::for_each_process_module(processidentifier, [&](auto & moduleentry32)
      //      {

      //            return !straSuffix.case_insensitive_suffixes(string(moduleentry32.szModule)) && !stra.case_insensitive_contains(string(moduleentry32.szModule));

      //      });

      //}


      //bool node::is_shared_library_busy(const string_array_base & stra)
      //{

      //   return ::acme_windows::predicate_process([&](auto pid)
      //      {

      //            return !is_shared_library_busy(pid, stra);

      //      });

      //}



      bool process_contains_module(string & strImage, ::process_identifier processidentifier, const ::scoped_string & scopedstrLibrary) override;

      ::process_identifier_array shared_library_process(string_array_base & straProcesses, const ::scoped_string & scopedstrLibrary) override;

      bool is_process_running(::process_identifier processidentifier) override;

      ::process_identifier_array processes_identifiers();

      ::string get_environment_variable(const ::scoped_string & scopedstrEnvironmentVariable) override;

      ::string expand_environment_variables(const ::scoped_string & scopedstr) override;

      void set_environment_variable(const ::scoped_string & scopedstrEnvironmentVariable, const ::scoped_string & scopedstrValue) override;

      //virtual ::u32       get_file_attributes(const ::scoped_string & scopedstrFileName);
      //virtual ::file::path       get_current_directory();
      virtual ::i32              reg_query_value(HKEY hkey, const ::scoped_string & scopedstrSubKey, string & str);
      virtual  HICON             extract_icon(HINSTANCE hInst, const ::scoped_string & scopedstrExeFileName, ::u32 nIconIndex);
      virtual  void              delete_file(const ::file::path & path);
      //virtual  ::i32     get_menu_string(HMENU hMenu, ::u32 uDItem, string& str, ::u32 flags);
      //virtual  void        time_to_filetime(::matter* pobject, const ::earth::time& time, LPFILETIME pFileTime);


      array <::serial::port_info> list_serial_ports() override;

      string get_user_language() override;


      ::pointer < security_attributes > get_application_exclusivity_security_attributes() override;


      //void register_spa_file_type(const ::scoped_string & scopedstrAppIdHandler) override;
      //void start_program_files_app_app_admin(const ::scoped_string & scopedstrPlatform, const ::scoped_string & scopedstrConfiguration) override;


      void get_folder_path_from_user(::file::path & pathFolder) override;


      void register_dll(const ::file::path & pathDll);


      //::string expand_environment_variables(const ::scoped_string & scopedstr) override;

      virtual ::wstring expand_environment_variables(const ::wstring & wstr);

      //void implement(::pointer<::platform::node> & pnode, ::pointer<::platform::system> & psystem)override;

      void node_main()override;


      ::process_identifier current_process_identifier() override;


      void on_start_system() override;


      void create_app_shortcut(::platform::application * papp) override;


      //string get_local_mutex_name(const ::scoped_string & scopedstrAppId) override;
      //string get_local_id_mutex_name(const ::scoped_string & scopedstrAppId, const ::scoped_string & scopedstrId) override;
      //string get_global_mutex_name(const ::scoped_string & scopedstrAppId) override;
      //string get_global_id_mutex_name(const ::scoped_string & scopedstrAppId, const ::scoped_string & scopedstrId) override;


      void open_internet_link(const ::scoped_string& scopedstrUrl, const ::scoped_string& scopedstrProfile = {}, const ::scoped_string& scopedstrTarget = {}) override;
      void shell_launch(const ::scoped_string & scopedstrUrl) override;


      bool stdin_has_input_events() override;
      void flush_stdin_input_events() override;
      void flush_stdin() override;

      //void defer_initialize_callstack() override;
      //string get_callstack(const scoped_string & strFormat, ::i32 iSkip, void * caller_address, ::i32 iCount) override;


      ::pointer < ::acme::exclusive > _get_exclusive(::particle * pparticleContext, const ::scoped_string & scopedstrName, ::security_attributes * psecurityattributes = nullptr) override;
      ::i32 get_current_process_affinity_order() override;


      void call_async(const ::scoped_string & scopedstrPath, const ::scoped_string & scopedstrParam, const ::scoped_string & scopedstrDir, ::e_display edisplay, bool bPrivileged, ::u32 * puiPid = nullptr) override;
      void call_sync(const ::scoped_string & scopedstrPath, const ::scoped_string & scopedstrParam, const ::scoped_string & scopedstrDir, ::e_display edisplay, const class time & timeTimeout, ::property_set & set, ::i32 * piExitCode) override;


      void launch_application(::particle * pparticle, const ::scoped_string & scopedstrAppId, const ::scoped_string & scopedstrParams, ::i32 iBitCount) override;


      //void shell_open(const ::file::path & path, const ::scoped_string & scopedstrParams = "", const ::file::path & pathFolder = {}) override;
      //void open_url(const ::scoped_string & scopedstrUrl) override; //
      //void command_system(string_array_base & straOutput, ::i32 & iExitCode, const scoped_string & str, enum_command_system ecommandsystem = e_command_system_none, const class time & timeTimeout = ::time::infinity(), ::particle * pparticleSynchronization = nullptr, ::file::file * pfileLog = nullptr) override;
      virtual ::i32 _command_system(const ::scoped_string& scopedstr, const ::scoped_string& scopedstrCommand, const trace_function& tracefunction, const ::file::path& pathWorkingDirectory, ::e_display edisplay, bool bInteractive);
      bool run_terminal_command(const ::scoped_string & command, const ::file::path & directory, const trace_function & trace, const ::function < ::string() > & input, const memory_dump_function & output, ::i32 & exitCode) override;
      ::i32 command_system(const ::scoped_string& scopedstr, const trace_function& tracefunction = nullptr, const ::file::path& pathWorkingDirectory = {}, ::e_display edisplay = e_display_none) override;
      ::i32 command_system_memory(const ::scoped_string& scopedstr, bool bInteractive = false, const memory_dump_function& memorydumpfunction = nullptr, const ::file::path& pathWorkingDirectory = {}, ::e_display edisplay = e_display_none) override;
      //::i32 command_system(const ::scoped_string& scopedstr, const class ::time& timeOut = 15_min) override;
      //::i32 interactive_command_system(const ::scoped_string& scopedstrPrompt, const ::scoped_string& scopedstrCommand, const trace_function& tracefunction = nullptr, const ::file::path& pathWorkingDirectory = {}, ::e_display edisplay = e_display_none) override;
      //void open_terminal_and_run(const ::scoped_string& scopedstr);
      void launch_command_system(const ::scoped_string& scopedstr, const ::file::path& pathWorkingDirectory = {}, ::e_display edisplay = e_display_none) override;
      ::i32 synchronous_posix_terminal(const ::scoped_string& scopedstrCommand, enum_posix_shell eposixshell = e_posix_shell_system_default, const trace_function& tracefunction = nullptr) override;


      void shell_execute_async(const scoped_string & strFile, const scoped_string & strParams, const ::file::path& pathWorkingDirectory = {}) override;
      ::i32 shell_execute_sync(const scoped_string & strFile, const scoped_string & strParams, const class time & timeTimeout = 1_minute, const ::file::path& pathWorkingDirectory = {}) override;

      void root_execute_async(const scoped_string & strFile, const scoped_string & strParams, const ::file::path& pathWorkingDirectory = {}) override;
      ::i32 root_execute_sync(const scoped_string & strFile, const scoped_string & strParams, const class time & timeTimeout = 1_minute, const ::file::path& pathWorkingDirectory = {}) override;

      bool set_process_priority(::enum_priority epriority) override;
      ::string get_command_line() override;

      ::i32 get_current_processor_index() override;
      ::i32 get_current_process_maximum_affinity() override;

      //::i32 get_current_process_affinity_order() override;
      ::u64 translate_processor_affinity(::i32 i) override;


      void _node_file_dialog(::file::file_dialog * pdialog) override;
      void _node_folder_dialog(::file::folder_dialog* pdialog) override;

      //::file::path library_file_name(const ::scoped_string & scopedstr) override;

      virtual ::string registry_environment_variable_to_system(const ::scoped_string & scopedstr);
      virtual ::string system_environment_variable_to_registry(const ::scoped_string & scopedstr);
      virtual ::i32 environment_variable_registry_payload_type(const ::scoped_string& scopedstr);

      ::string get_user_permanent_environment_variable(const ::scoped_string & scopedstr) override;
      ::string get_system_permanent_environment_variable(const ::scoped_string& scopedstr) override;
      void set_user_permanent_environment_variable(const ::scoped_string & scopedstr, const ::scoped_string & strPayload, bool bNoSystemNotify = false) override;
      void system_notify_environment_variable_change() override;

      void _update_process_environment_variable(const ::scoped_string& scopedstr);
      void update_process_environment_variables() override;


//#ifdef WINDOWS_DESKTOP

      ::e_status _defer_beta_use_unicode_utf8() override;

      virtual ::e_status _beta_use_unicode_utf8();

      bool _has_beta_use_unicode_utf8() override;

      bool _is_visual_studio_installed() override;

      bool _is_tortoise_git_installed() override;

      bool _is_smart_git_installed() override;

      bool _is_msys2_installed() override;

      bool has_posix_shell_command(const ::scoped_string& scopedstr, enum_posix_shell eposixshell) override;

      void install_posix_shell_command(const ::scoped_string& scopedstr, enum_posix_shell eposixshell, const ::trace_function & tracefunction) override;

      ::string posix_shell_command_install_package(const ::scoped_string& scopedstr, enum_posix_shell eposixshell = e_posix_shell_system_default) override;

      //bool _has_msys2_command(const ::scoped_string& scopedstr) override;

      //void _install_msys2_package(const ::scoped_string& scopedstr) override;

      bool _is_strawberry_perl_installed() override;

      bool _is_code_exe_user_path_environment_variable_ok(::string* pstrCorrectPath = nullptr, const_char_pointer pszPath = nullptr) override;

      bool _is_coder_mode_enabled() override;

      void _enable_coder_mode(bool bEnable) override;

//#endif

      void set_user_run_once(const ::scoped_string& scopedstrLabel, const ::scoped_string& scopedstrCommand) override;
     

      ////void unzip_to_folder(const ::file::path& pathFolder, const ::file::path& pathZip) override;


      ////https ://social.msdn.microsoft.com/Forums/vstudio/en-US/45668d18-2840-4887-87e1-4085201f4103/visual-c-to-unzip-a-zip-file-to-a-specific-directory
      //// removed return type and changed error returns to exceptions
      //// replace __try __finally with at_end_of_scope
      //// changed arguments to ansi_character * and used bstring class for string conversion
      //// use of comptr to guard COM objets and variant to guard VARIANTs
      //virtual void _unzip_to_folder(const_char_pointer pszZip, const_char_pointer pszFolder);
   
      ::pointer <::operating_system::summary > operating_system_summary() override;

      void launch_app(const ::scoped_string & scopedstr, const_char_pointer *argv, ::i32 iFlags) override;


      // ::pointer < ::operating_system::application > module_path_application(const ::scoped_string & scopestr) override;


      void integration_factory() override;


      void play_sound(const ::file::path& path) override;


      //void speak(const ::scoped_string& scopedstr, const ::scoped_string& scopedstrLang = "en-us", enum_gender egender = e_gender_none) override;

      ::string default_component_implementation(const ::scoped_string& scopedstrComponentName) override;

      ::string operating_system_application_version() override;

      bool has_command(const ::scoped_string& scopedstrCommand) override;

      //using ::acme_windows_common::node::get_command_output;

      ::i32 command(const ::scoped_string& scopedstr, const trace_function& tracefunction) override;

      
      //::i32 get_command_output(::string& strOutput, const ::scoped_string& scopedstr, const class ::time& timeOut) override;
      ::file::path _get_power_shell_path() override;

      ::file::path _get_cmd_path() override;

      //::i32 building_core_count(bool bDedicatedBuilder) override;

      //::i32 performance_core_count() override;

      //::i32 efficiency_core_count() override;
      bool _is_google_chrome_installed() override;
      bool _is_opera_browser_installed() override;
      bool _is_visual_studio_code_installed() override;

      //void do_windowing_system_factory() override;
      
      
      bool defer_component_factory(const ::scoped_string & scopedstrComponent) override;

      void realize(::particle_pointer pparticle) override;


      void calculate_onedrive_installed() override;


      void defer_register_server_library(const ::platform::uuid & uuid, const ::file::path & path) override;
      void defer_unregister_server_library(const ::platform::uuid & uuid, const ::file::path & path) override;
      bool is_server_library_registered(::file::path & path, const ::platform::uuid & uuid) override;


      ::string get_host_name() override;


      ::file::path _get_font_path_from_name(const ::scoped_string & scopedstrName) override;
      virtual ::file::path __get_font_path_from_name(const ::scoped_string& scopedstrName, bool bTrueType);

      void restart_application() override;
      ::i32_size get_main_monitor_size() override;
      ::string get_current_operating_system_name() override;
      ::string get_more_operating_system_version_information() override;
      ::string_array_base get_operating_system_information_lines() override;


      memsize get_current_memory_usage() override;


      void defer_install_store_dependencies() override;

      //virtual void defer_init_os_version_info();

      bool _windows_isVistaOrLater() override;


      /// <summary>
      /// 
      /// </summary>
      /// <param name="pathExecutable"></param>
      /// <param name="processidentifiera"></param>
      /// <returns>allMatchingProcessesWereTerminated</returns>
      bool terminate_other_instances_by_executable_path(const ::file::path & pathExecutable, const ::comparable_array_base < process_identifier > & processidentifiera) override;

      ::file::path _process_handle_module_path(const unique_handle & uniquehandle);


   };


} // namespace acme



