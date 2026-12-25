// created by Camilo 2021-01-31 04:56 BRT <3CamiloSasukeThomasBorregaardSoerensen
#include "platform.h"
#undef USUAL_OPERATING_SYSTEM_SUPPRESSIONS
#include "cursor.h"
#include "display.h"
#include "graphics.h"
#include "icon.h"
#include "monitor.h"
#include "system_interaction.h"
#include "window.h"
#include "windowing.h"
#include "acme/constant/activate.h"
#include "acme/constant/id.h"
#include "acme/constant/user_message.h"
#include "acme/constant/timer.h"
#include "acme/exception/exception.h"
#include "acme/exception/interface_only.h"
#include "acme/handler/topic.h"
#include "acme/nano/nano.h"
#include "acme/user/micro/user.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/platform/node.h"
#include "acme/prototype/geometry2d/_text_stream.h"
#include "acme/windowing/windowing.h"
//#include "aura_windows/interaction_impl.h"
#include "apex/gpu/approach.h"
#include "apex/gpu/window_attachment.h"
#include "aura/graphics/draw2d/draw2d.h"
#include "aura/graphics/draw2d/graphics.h"
#include "aura/graphics/draw2d/graphics_pointer.h"
#include "aura/graphics/draw2d/window_attachment.h"
#include "aura/graphics/graphics/graphics.h"
#include "aura/user/user/interaction_graphics_thread.h"
#include "aura/user/user/interaction_thread.h"
#include "aura/message/user.h"
#include "aura/user/user/user.h"
#include "aura/user/user/system.h"
//#include "acme/operating_system/windows/nano/user/user.h"
#include "aura/platform/session.h"
#include "aura/platform/system.h"
#include "aura/windowing/placement_log.h"
#include "operating_system-windows/aura_windows/layered_window_buffer.h"
#include "acme/operating_system/windows_common/com/comptr.h"
#include "acme_windowing_win32/activation_token.h"

#include "acme/_operating_system.h"
#include "acme/operating_system/windows_common/_string.h"
#include "acme/operating_system/windows/top_level_enum.h"
#include "acme/operating_system/windows/windows.h"


#include <dwmapi.h>
#include <shellapi.h>

#define IDI_ICON_WINDOW 256


HRESULT SetTouchDisableProperty(HWND hwnd, BOOL fDisableTouch);


::u32 get_dpi_for_window(const ::operating_system::window & operatingsystemwindow);


bool is_registered_windows_message(::u32 message);


//CLASS_DECL_ACME HWND windows_get_mouse_capture();


#undef ALOG_CONTEXT
#define ALOG_CONTEXT ::trace_object(::trace_category_windowing)
//wstring CLASS_DECL_WINDOWING_WIN32 windows_get_user_interaction_window_class(::user::interaction * puserinteraction);

extern CLASS_DECL_ACME const unichar gen_Wnd[]; // simple child windows/controls
extern CLASS_DECL_ACME const unichar gen_WndControlBar[]; // controls with gray backgrounds
extern CLASS_DECL_ACME const unichar gen_WndMDIFrame[];
extern CLASS_DECL_ACME const unichar gen_WndFrameOrImpact[];
extern CLASS_DECL_ACME const unichar gen_WndOleControl[];


CLASS_DECL_WINDOWING_WIN32 WNDPROC windows_user_interaction_impl_get_window_procedure();


bool has_autohide_appbar(::u32 edge, const i32_rectangle &mon);


CLASS_DECL_WINDOWING_WIN32 bool __is_combo_box_control(HWND hwnd, ::u32 nStyle);


CLASS_DECL_WINDOWING_WIN32 bool __check_center_dialog(const ::scoped_string &scopedstrResource);


CLASS_DECL_WINDOWING_WIN32 bool __compare_class_name(HWND hwnd, const ::scoped_string &scopedstrClassName);


CLASS_DECL_WINDOWING_WIN32 bool hook_window_create(::windowing_win32::window *pwindow);


CLASS_DECL_WINDOWING_WIN32 bool unhook_window_create();


CLASS_DECL_WINDOWING_WIN32 void reset_message_cache();


namespace windowing_win32
{


   window::window()
   {

      //m_hbitmapProto = nullptr;
      //m_hdcProto = nullptr;
      //m_pbitsProto = nullptr;
      m_hglrcProto = nullptr;
      //m_bSizeMoveMode = false;
      m_uOpacity = 255;

      //m_hmenuSystem = nullptr;

      //m_pWindow4 = this;


      //set_layer(LAYERED_IMPL, this);
      //m_plongmap  = ___new iptr_to_iptr;

      //      m_iXic = 0;
      //
      //      m_xic = nullptr;
      //
      //      for (auto &i : m_iaNetWmState)
      //      {
      //
      //         i = -1;
      //
      //      }
      //
      //      m_hcursorLast = 0;
      //
      //      m_htask = 0;
      //
      //      m_window = None;

      m_bTrackMouseLeave = false;

      //m_pwindow = nullptr;

      m_bMessageOnlyWindow = false;

      //      m_osdisplay = nullptr;
      //
      //      zero(m_visual);
      //
      //      m_iDepth = -1;
      //
      //      m_iScreen = -1;
      //
      //      m_colormap = None;
      //
      //      m_iXic = 0;

   }


   window::~window()
   {

      //::acme::del(m_plongmap);

   }


#ifdef _DEBUG


   ::i64 window::increment_reference_count()
   {

      return ::windowing::window::increment_reference_count();

   }


   ::i64 window::decrement_reference_count()
   {

      return ::windowing::window::decrement_reference_count();

   }


#endif

   //void window::assert_ok() const
   //{

   //   //::windowing_win32::window::assert_ok();

   //   //if (((::windowing_win32::window *)this)->_HWND() == nullptr)
   //   //   return;     // null (unattached) windows are valid

   //   //// check for special wnd??? values
   //   //ASSERT(HWND_TOP == nullptr);       // same as desktop
   //   //if (((::windowing_win32::window *)this)->_HWND() == HWND_BOTTOM)
   //   //{
   //   //}
   //   //else if (((::windowing_win32::window *)this)->_HWND() == HWND_TOPMOST)
   //   //{
   //   //}
   //   //else if (((::windowing_win32::window *)this)->_HWND() == HWND_NOTOPMOST)
   //   //{
   //   //}
   //   //else
   //   //{
   //   //   // should be a normal window
   //   //   ASSERT(::IsWindow(((::windowing_win32::window *)this)->_HWND()));

   //   //}
   //}

   //
   //void window::dump(dump_context & dumpcontext) const
   //{

   //   //::windowing_win32::window::dump(dumpcontext);

   //   //dumpcontext << "\nm_oswindow_ = " << ((::windowing_win32::window *)this)->_HWND();

   //   //if (((::windowing_win32::window *)this)->_HWND() == nullptr || ((::windowing_win32::window *)this)->_HWND() == HWND_BOTTOM ||
   //   //   ((::windowing_win32::window *)this)->_HWND() == HWND_TOPMOST || ((::windowing_win32::window *)this)->_HWND() == HWND_NOTOPMOST)
   //   //{
   //   //   // not a normal window - nothing more to dump
   //   //   return;
   //   //}

   //   //if (!::IsWindow(((::windowing_win32::window *)this)->_HWND()))
   //   //{
   //   //   // not a valid window
   //   //   dumpcontext << " (illegal hwnd)";
   //   //   return; // don't do anything more
   //   //}

   //   ////auto puserinteraction = psystem->ui_from_handle(((::windowing_win32::window *)this)->_HWND());
   //   ////if (puserinteraction->m_pwindow != (::user::window *)this)
   //   ////   dumpcontext << " (Detached or temporary window)";
   //   ////else
   //   ////   dumpcontext << " (permanent window)";

   //   ////wchar_t szBuf[64];
   //   ////::GetClassNameW(((::windowing_win32::window *)this)->_HWND(), szBuf, _countof(szBuf));
   //   ////dumpcontext << "\nclass name = \"" << szBuf << "\"";

   //   ////::i32_rectangle rectangle;
   //   ////((::windowing_win32::window *)this)->puserinteraction->layout().window().screen_rect(&rectangle);
   //   ////dumpcontext << "\nrect = " << i32_rectangle;
   //   ////dumpcontext << "\nparent ::user::window * = " << ::hex::lower_from((::iptr)((::windowing_win32::window *)this)->get_parent());

   //   ////dumpcontext << "\nstyle = " << (uptr)::GetWindowLong(((::windowing_win32::window *)this)->_HWND(), GWL_STYLE);
   //   ////if (::GetWindowLong(((::windowing_win32::window *)this)->_HWND(), GWL_STYLE) & WS_CHILD)
   //   ////   dumpcontext << "\nid = " << __get_dialog_control_id(((::windowing_win32::window *)this)->_HWND());

   //   ////dumpcontext << "\n";

   //}


   //void window::install_system_interaction_message_handling(::user::interaction * puserinteraction)
   //{

   //   auto pchannel = puserinteraction->m_pwindow;

   //   USER_MESSAGE_LINK(WM_SETTINGCHANGE, pchannel, this, &window::_001OnMessage);
   //   USER_MESSAGE_LINK(WM_FONTCHANGE, pchannel, this, &window::_001OnMessage);

   //}


   void window::prio_install_message_routing(::channel *pchannel)
   {

      ::windowing::window::prio_install_message_routing(pchannel);

      USER_MESSAGE_LINK(::user::e_message_paint, pchannel, this, &window::on_message_paint);
      USER_MESSAGE_LINK(::user::e_message_destroy, pchannel, this, &window::on_message_destroy);
      USER_MESSAGE_LINK(::user::e_message_non_client_destroy, pchannel, this, &window::on_message_non_client_destroy);
      USER_MESSAGE_LINK(WM_GETICON, pchannel, this, &window::on_message_get_icon);
      //USER_MESSAGE_LINK(WM_SETTINGCHANGE, pchannel, this, &window::_001OnMessage);
      //USER_MESSAGE_LINK(WM_FONTCHANGE, pchannel, this, &window::_001OnMessage);


      //USER_MESSAGE_LINK(::user::e_message_create, pchannel, pimpl, &::windowing::window::_001OnPrioCreate);
      auto psystem = system();

      //auto pnode = psystem->m_pnode->m_pWindowingWin32Node;

      //auto emessageTaskbarCreated = pnode->m_emessageWindowsTaskbarCreatedMessage;

      auto pwin32windowing = win32_windowing();

      auto emessageTaskbarCreated = pwin32windowing->m_emessageWindowsTaskbarCreatedMessage;

      if (emessageTaskbarCreated != ::user::e_message_undefined)
      {

         USER_MESSAGE_LINK(emessageTaskbarCreated, pchannel, this, &window::_001OnTaskbarCreated);

      }

   }


   void window::last_install_message_routing(::channel *pchannel)
   {

      USER_MESSAGE_LINK(::user::e_message_create, pchannel, this, &window::_001OnCreate);
      USER_MESSAGE_LINK(::user::e_message_window_position_changing, pchannel, this, &window::_001OnWindowPosChanging);
      USER_MESSAGE_LINK(::user::e_message_window_position_changed, pchannel, this, &window::on_message_window_position_changed);
      USER_MESSAGE_LINK(WM_SYSCOMMAND, pchannel, this, &window::_001OnSysCommand);
      USER_MESSAGE_LINK(WM_COMMAND, pchannel, this, &window::_001OnSysCommand);

      ::windowing::window::last_install_message_routing(pchannel);

      USER_MESSAGE_LINK(WM_ACTIVATE, pchannel, this, &window::_001OnActivate);
#if !defined(__REACTOS__)
      USER_MESSAGE_LINK(WM_DWMNCRENDERINGCHANGED, pchannel, this, &window::_001OnDwmNcRenderingChanged);
#endif

   }


   //void window::install_message_routing(channel * pchannel)
   //{

   //   //::windowing::window::install_message_routing(pchannel);

   //   USER_MESSAGE_LINK(::user::e_message_create, pchannel, this, &window::_001OnCreate);
   //   USER_MESSAGE_LINK(::user::e_message_window_position_changed, pchannel, this, & window::on_message_window_position_changed);

   //   auto puserinteraction = user_interaction();

   //   //auto pimpl = m_pwindow.m_p;

   //   if (!puserinteraction->m_bMessageWindow)
   //   {

   //      //USER_MESSAGE_LINK(::user::e_message_redraw, pchannel, pimpl, &::windowing::window::_001OnRedraw);
   //      //USER_MESSAGE_LINK(::user::e_message_apply_visual, pchannel, pimpl, &::windowing::window::_001OnApplyVisual);


   //      //#ifndef LINUX
   //      //USER_MESSAGE_LINK(::user::e_message_move, pchannel, this, &window::on_message_move);
   //      //USER_MESSAGE_LINK(::user::e_message_size, pchannel, this, &window::on_message_size);
   //      //#endif


   //      //USER_MESSAGE_LINK(::user::e_message_show_window, pchannel, this, &window::on_message_show_window);
   //      //USER_MESSAGE_LINK(::user::e_message_kill_focus, pchannel, this, &window::on_message_kill_focus);
   //      //USER_MESSAGE_LINK(::user::e_message_set_focus, pchannel, this, &window::on_message_set_focus);
   //      //USER_MESSAGE_LINK(::user::e_message_set_cursor, pchannel, this, &window::on_message_set_cursor);

   //   }

   //   USER_MESSAGE_LINK(WM_ACTIVATE, pchannel, this, &window::_001OnActivate);
   //   USER_MESSAGE_LINK(WM_DWMNCRENDERINGCHANGED, pchannel, this, &window::_001OnDwmNcRenderingChanged);

   //   user_interaction()->install_message_routing(pchannel);


   //   USER_MESSAGE_LINK(::user::e_message_destroy, pchannel, this, &window::on_message_destroy);
   //   USER_MESSAGE_LINK(WM_GETICON, pchannel, this, &window::on_message_get_icon);

   //   //USER_MESSAGE_LINK(::user::e_message_create, pchannel, pimpl, &::windowing::window::_001OnPrioCreate);
   //   auto psystem = system();

   //   //auto pnode = psystem->m_pnode->m_pWindowingWin32Node;

   //   //auto emessageTaskbarCreated = pnode->m_emessageWindowsTaskbarCreatedMessage;

   //   auto pwin32windowing = win32_windowing();

   //   auto emessageTaskbarCreated = pwin32windowing->m_emessageWindowsTaskbarCreatedMessage;

   //   if (emessageTaskbarCreated != ::user::e_message_undefined)
   //   {

   //      USER_MESSAGE_LINK(emessageTaskbarCreated, pchannel, this, &window::_001OnTaskbarCreated);

   //   }

   //}


   ::operating_system::window window::operating_system_window() const
   {

      return m_windowswindow.as_operating_system_window();

   }


   //void window::_set_oswindow(const ::operating_system::window & operatingsystemwindow)
   //{

   //   m_hwnd = (HWND)oswindow;

   //}


   void window::destroy()
   {

      auto hwnd = ::as_HWND(this->operating_system_window());

      WNDPROC pfnWndProc = WNDPROC(::GetWindowLongPtr(hwnd, GWLP_WNDPROC));

      if (WNDPROC(::GetWindowLongPtr(hwnd, GWLP_WNDPROC)) == pfnWndProc)
      {

         WNDPROC pfnSuper = *GetSuperWndProcAddr();

         if (pfnSuper != nullptr)
         {

            ::SetWindowLongPtr(hwnd, GWLP_WNDPROC, reinterpret_cast<iptr>(pfnSuper));

         }

      }

      auto pacmewindowing = system()->m_pacmewindowing;

      if (pacmewindowing)
      {

         ::pointer<::windowing::windowing> pwindowing;

         pwindowing = pacmewindowing;

         if (pwindowing)
         {

            pwindowing->erase_window(this);

         }

      }

      set_HWND(nullptr);

      m_pdraw2dwindowattachment.defer_destroy_and_release();

      ::windowing::window::destroy();

      ::win32::acme::windowing::window::destroy();

   }


   ::windowing_win32::windowing *window::win32_windowing()
   {

      return dynamic_cast<::windowing_win32::windowing *>(windowing());

   }


   //void window::create_window(::windowing::window * pimpl)
   void window::create_window(::enum_parallelization eparallelization)
   {

      ::windowing::window::create_window(eparallelization);

   }


   //HWND window::_HWND() const 
   //{ 

   //   auto hwnd = ::as_HWND(this->operating_system_window());
   //   
   //   return hwnd; 
   //
   //}


   void window::set_HWND(HWND hwnd) 
   { 
      
      m_windowswindow = hwnd;
   
   }



   void window::_create_window()
   {

      // 1. Force message queue creation
      MSG msg;
      PeekMessage(&msg, nullptr, 0, 0, PM_NOREMOVE);

      auto pwindowing = this->windowing();



      //auto pimpl = m_pwindow;

      //m_pimpl2 = m_pImpl2;

      wstring wstrClassName;

      wstrClassName = pwindowing->_windows_get_user_interaction_window_class(m_pacmeuserinteraction);

      auto puserinteraction = user_interaction();

      // if (!puserinteraction->m_pusersystem)
      //{

      //   puserinteraction->m_pusersystem = allocateø ::user::system();

      //}

      ::pointer<::user::system> pusersystem;

      if (puserinteraction && puserinteraction->is_system_message_window())
      {

         pusersystem = allocateø::user::system();

      }
      else
      {

         if (puserinteraction && puserinteraction->m_pusersystem)
         {

            pusersystem = user_interaction()->m_pusersystem;

         }
         else
         {

            pusersystem = allocateø ::user::system();

         }

      }

      if (puserinteraction && !puserinteraction->pre_create_window(puserinteraction->m_pusersystem))
      {

         //return false;

         throw ::exception(error_failed);

      }

      //m_pwindow = pimpl;

      //m_pwindow = this;

      //puserinteraction->m_pwindow = this;

      if (puserinteraction && puserinteraction->m_bMessageOnlyWindow)
      {

         puserinteraction->m_ewindowflag -= e_window_flag_graphical;

      }

      if (puserinteraction && puserinteraction->is_graphical())
      {

         auto pwindowing = puserinteraction->windowing();

         auto pdisplay = pwindowing->display();

         auto rectangleUnion = pdisplay->get_monitor_union_rectangle();

         m_sizeRaw = m_sizeRaw.maximum(rectangleUnion.size());

      }

      //install_message_routing(puserinteraction);

      wstring wstrWindowName;

#if 0

      WCHAR szTitle[256];
      WCHAR szWindowClass[256];

      wcscpy(szTitle, L"123");
      wcscpy(szWindowClass, L"WindowsDestkop1");

      //HWND hwnd = CreateWindowExW(pusersystem->m_createstruct.dwExStyle, szWindowClass, wstrWindowName, pusersystem->m_createstruct.style,
        // pusersystem->m_createstruct.x, pusersystem->m_createstruct.y, pusersystem->m_createstruct.cx, pusersystem->m_createstruct.cy, pusersystem->m_createstruct.hwndParent, pusersystem->m_createstruct.hMenu, pusersystem->m_createstruct.hInstance, pusersystem->m_createstruct.lpCreateParams);
      HWND hwnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPED,
         CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, pusersystem->m_createstruct.hInstance, nullptr);
      //if (!hwnd)
      //{
         //return false;
      //}

      ::ShowWindow(hwnd, SW_SHOWNORMAL);
      ::UpdateWindow(hwnd);

#if 0

      MSG msg;

      // Main message loop:
      while (mq_get_message(&msg, nullptr, 0, 0))
      {
         //if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
         {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
         }
      }

#else

      m_puserthread->run();

#endif

      //return true;

#else

      ::u32 dwExStyle = 0;

      ::u32 dwStyle = 0;

      //auto pusersystem = puserinteraction->m_pusersystem.get();

      if (puserinteraction)
      {

         wstrWindowName = puserinteraction->m_strWindowText2;

      }

      ::i32 x = 0;
      ::i32 y = 0;
      ::i32 cx = 0;
      ::i32 cy = 0;

      HWND hwndParent = nullptr;

      if (puserinteraction && puserinteraction->m_bMessageOnlyWindow)
      {

         hwndParent = HWND_MESSAGE;
         dwExStyle = 0;
         dwStyle = 0;

      }
      else
      {

         win32_windowing()->__synthesizes_creates_styles(puserinteraction, dwExStyle, dwStyle);
         if (puserinteraction && (puserinteraction->m_ewindowflag & e_window_flag_satellite_window))
         {
            auto powner = puserinteraction->owner_interaction();
            if (powner && powner->window())
            {
               // For a top-level popup, CreateWindowEx's parent parameter is its owner.
               hwndParent = ::as_HWND(powner->window()->operating_system_window());
               dwExStyle &= ~WS_EX_APPWINDOW;
            }
         }

         x = m_pointWindow.x;

         y = m_pointWindow.y;

         cx = m_sizeWindow.cx;

         cy = m_sizeWindow.cy;

         // if (puserinteraction)
         // {
         //
         //    x = puserinteraction->const_layout().sketch().origin().x;
         //    y = puserinteraction->const_layout().sketch().origin().y;
         //    cx = puserinteraction->const_layout().sketch().size().cx;
         //    cy = puserinteraction->const_layout().sketch().size().cy;
         //
         // }
         // else
         // {
         //
         //    x = m_pacmeuserinteraction->get_rectangle().left;
         //
         //    y = m_pacmeuserinteraction->get_rectangle().top;
         //
         //    cx = m_pacmeuserinteraction->get_rectangle().width();
         //
         //    cy = m_pacmeuserinteraction->get_rectangle().height();
         //
         // }

      }

      //pusersystem->m_pwindow = this;

      HMENU hmenu = nullptr;

      auto hinstance = ::windows::hinstance_from_function(reinterpret_cast<void *>(::windows::window::s_window_procedure));

      void *lpCreateParams = (::windows::window *)this;

      bool bWsChildStyle = dwStyle & WS_CHILD;

      DWORD dwLastErrorPreCreateWindow = ::GetLastError();

      if (puserinteraction)
      {

         auto edisplaySketch = puserinteraction->const_layout().sketch().display();

         if (is_equivalent_in_equivalence_sink(edisplaySketch, e_display_normal))
         {

            ::i32_rectangle rectangleRequest;

            rectangleRequest.left = x;
            rectangleRequest.top = y;
            rectangleRequest.set_size({cx, cy});

            puserinteraction->set_window_normal_stored_rectangle(rectangleRequest);

         }

      }

      if (puserinteraction && puserinteraction->is_graphical())
      {

         if (platform_application()->is_using_gpu())
         {

            auto pgpuapproach = platform_application()->get_gpu_approach();

            pgpuapproach->gpu_on_before_create_window(this);

         }

         //draw2d()->on_before_create_window(this);

      }


      //dwStyle = WS_VISIBLE | WS_POPUP;

      //dwExStyle = 0;

      //dwExStyle &=~ WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOPMOST; // Using WS_EX_LAYERED loses the GPU-friendliness
      //dwExStyle &=  ~WS_EX_LAYERED ; // Using WS_EX_LAYERED loses the GPU-friendliness
      //dwStyle |= WS_EX_NOREDIRECTIONBITMAP;
      //dwExStyle |= WS_EX_NOREDIRECTIONBITMAP;
      //dwExStyle |= WS_EX_LAYERED;

#if defined(__REACTOS__)
      if (!is_composite())
      {
         dwExStyle &= ~WS_EX_LAYERED;
      }
#endif

      if (dwExStyle & WS_EX_LAYERED)
      {

         warning() << "layered";

      }

      ::string strTaskName = ::task_get_name();

      auto pszTaskName = strTaskName.c_str();

      auto iId = ::get_task()->m_itask.m_i;

      HWND hwndResult = ::CreateWindowExW(
         dwExStyle,
         wstrClassName,
         wstrWindowName,
         dwStyle,
         x,
         y,
         cx,
         cy,
         hwndParent,
         hmenu,
         (HINSTANCE) hinstance,
         lpCreateParams);

      if (!hwndResult || !_HWND() || hwndResult != _HWND())
      {

         auto lasterror = ::windows::get_last_error();

         string strLastError = ::windows::last_error_message(lasterror);

         string strMessage;

         strMessage.formatf("%s\n\nSystem Error Code: %d", strLastError.c_str(), lasterror.m_uLastError);

         warning()(e_trace_category_appmsg) << "Warning: Window creation failed: get_last_error returned:";

         warning()(e_trace_category_appmsg) << strMessage;

         if (lasterror == 0x0000057e)
         {

            informationf("Cannot create a top-level child window.");
         }
         else
         {

            informationf("%s", strMessage);
         }

         throw ::exception(error_failed);

      }

      system()->acme_windowing()->add_window(this);

#endif

      if (puserinteraction && puserinteraction->is_graphical())
      {

         m_pdraw2dwindowattachment = draw2d()->allocate_draw2d_window_attachment(this);

         m_pdraw2dwindowattachment->initialize_window_attachment(this);

      }

      if (puserinteraction && puserinteraction->is_graphical())
      {

         if (platform_application()->is_using_gpu())
         {

            auto pgpuapproach = platform_application()->m_pgpuapproach;

            m_papexgpuwindowattachment = pgpuapproach->allocate_gpu_window_attachment(this);

            if (m_papexgpuwindowattachment)
            {

               m_papexgpuwindowattachment->initialize_gpu_window_attachment(this);

            }

         }

      }

      if (puserinteraction && puserinteraction->is_graphical())
      {

         //draw2d()->on_create_window(this);

      // SendMessage(m_hwnd, ::user::e_message_after_create, 0, 0);

         if (puserinteraction->m_bEdgeGestureDisableTouchWhenFullscreen)
         {

            auto hwnd = ::as_HWND(this->operating_system_window());

            SetTouchDisableProperty(hwnd, true);

         }

      }

      if (puserinteraction)
      {

         puserinteraction->m_ewindowflag += ::e_window_flag_is_window;

      }

      //auto hwnd = ::as_HWND(this->operating_system_window());

      bool bUnicode = ::IsWindowUnicode(::as_HWND(this->operating_system_window())) != false;

      if (bUnicode)
      {

         output_debug_string("window is unicode");

      }
      else
      {

         output_debug_string("window is ANSI");

      }

      //if (hwnd != _HWND())
      //{

      //   set_hwnd(hwnd);

      //}

      //if (_get_ex_style() & WS_EX_LAYERED)
      //{

      //   ::pointer < layered_window_buffer > playeredwindowbuffer = m_pgraphicsgraphics->m_pwindowbuffer;

      //   playeredwindowbuffer->m_uExtraFlagsSetWindowPos =
      //      SWP_NOZORDER |
      //      SWP_ASYNCWINDOWPOS
      //      //| SWP_FRAMECHANGED
      //      //| SWP_NOSENDCHANGING
      //      | SWP_NOREDRAW
      //      | SWP_NOCOPYBITS
      //      //| SWP_DEFERERASE
      //      | SWP_NOACTIVATE;
      //   //| SWP_SHOWWINDOW;
      //}


      ////puserinteraction->increment_reference_count();

      //puserinteraction->on_finished_window_creation();

      ////puserinteraction->m_ewindowflag |= e_window_flag_window_created;

   }


   //void window::_create_window()
   //{


   //}


   void window::window_update_screen()
   {

      //      if(m_interlockedPostedScreenUpdate > 0)
      //      {
      //
      //         return;
      //
      //      }
      //
      //      m_interlockedPostedScreenUpdate++;

      //windowing()->windowing_post([this]()
      //                          {
      if (m_pgraphicsgraphics)
      {

         if (m_pgraphicsgraphics->is_single_buffer_mode())
         {

            return;

         }

         //_synchronous_lock synchronouslock(user_synchronization());

         //display_lock displayLock(x11_display()->Display());

         //auto pimpl = m_pwindow;

         //configure_window_unlocked();

         //user_interaction()->user_send([pimpl]()
         // {


         m_pgraphicsgraphics->update_screen();

         //});
         //bool bWindowsApplyVisual = true;

         auto puserinteraction = user_interaction();

         if (!puserinteraction)
         {

            return;

         }

         auto &edisplayOutput = user_interaction()->const_layout().output().m_edisplay;

         auto &edisplayDesign = user_interaction()->const_layout().design().m_edisplay;

         if (edisplayOutput != edisplayDesign)
         {

            user_interaction()->layout().m_statea[::user::e_layout_output].m_edisplay = edisplayDesign;

            //user_interaction()->send_message(::user::e_message_show_window, ::is_screen_visible(edisplayDesign) ? 1 : 0);

         }

         //pbuffer->_update_screen_lesser_lock();

      }


      //auto pimpl = m_pwindow;

      m_pgraphicsthread->on_graphics_thread_iteration_end();

      //                                  });

      //m_interlockedPostedScreenUpdate--;

   }


   //bool window::has_capture() const
   //{

   //   return ::GetCapture() == _HWND();

   //}


   //bool window::has_keyboard_focus() const
   //{

   //   return ::GetFocus() == _HWND();

   //}


   //void window::_001OnMessage(::message::message * pmessage)
   //{

   //   if (pmessage != nullptr)
   //   {

   //      wparam wparam = pmessage->m_wparam;

   //      lparam lparam = pmessage->m_lparam;

   //      string strLparamString;

   //      if (pmessage->m_eusermessage == WM_SETTINGCHANGE && wparam == 0)
   //      {

   //         strLparamString = (const WCHAR *)(LPARAM(lparam));

   //      }

   //      if (pmessage->m_eusermessage == WM_FONTCHANGE)
   //      {

   //         auto psystem = system();

   //         ::cast < ::manager > pmanager = psystem;

   //         if (pmanager)
   //         {

   //            pmanager->signal(id_operating_system_font_list_change);

   //         }

   //         //auto ptopic = psystem->topic(id_os_font_change);

   //         //psystem->handle_subject(ptopic);

   //         //fork([this]()
   //           // {

   //              // psession->call(e_routine_font_change);

   //            //});

   //      //}
   //      }
   //      else if (pmessage->m_eusermessage == WM_SETTINGCHANGE && strLparamString == "ImmersiveColorSet")
   //      {

   //         //auto pnode = system()->m_pnode;

   //         //pnode->fetch_user_color();

   //         system()->acme_windowing()->fetch_system_background_color();

   //      }
   //      else if (pmessage->m_eusermessage == ::user::e_message_display_change ||
   //         (pmessage->m_eusermessage == WM_SETTINGCHANGE &&
   //            (pmessage->m_wparam == SPI_SETWORKAREA)))
   //      {

   //         output_debug_string("WM_SETTINGCHANGE SPI_SETWORKAREA");

   //         //throw_todo();

   //         //psystem->enum_display_monitors();

   //         //::pointer<::user::interaction>puserinteraction;

   //         //while(psystem->get_frame(puserinteraction))
   //         //{

   //         //   try
   //         //   {

   //         //      puserinteraction->post_message(::user::e_message_display_change);

   //         //   }
   //         //   catch(...)
   //         //   {
   //         //   }

   //         //}


   //      }

   //   }

   //}


   void window::_001OnTaskbarCreated(::message::message *pmessage)
   {

      ::topic topic(id_task_bar_created);

      user_interaction()->handle(&topic, nullptr);

   }


   //bool window::defer_set_icon()
   //{

   //   //::i32 iSmallIconCx = ::GetSystemMetrics(SM_CXSMICON);
   //   //::i32 iSmallIconCy = ::GetSystemMetrics(SM_CYSMICON);
   //   //::i32 iIconCx = ::GetSystemMetrics(SM_CXICON);
   //   //::i32 iIconCy = ::GetSystemMetrics(SM_CXICON);
   //   ::i32 iSmallIconCx = 256;
   //   ::i32 iSmallIconCy = 256;
   //   ::i32 iIconCx = 256;
   //   ::i32 iIconCy = 256;

   //   //HICON hiconSmall = (HICON) ::LoadIcon((HINSTANCE)system()->m_hinstanceThis, MAKEINTRESOURCE(128));

   //   HICON hiconSmall =(HICON) ::LoadImage((HINSTANCE)system()->m_hinstanceThis, MAKEINTRESOURCE(128), IMAGE_ICON, 0, 0, LR_DEFAULTCOLOR | LR_DEFAULTSIZE);
   //   //HICON hicon = (HICON)::LoadImage((HINSTANCE)system()->m_hinstanceThis, MAKEINTRESOURCE(128), IMAGE_ICON, iIconCx, iIconCy, LR_DEFAULTCOLOR);
   //   HICON hicon = nullptr;

   //   if (!hicon)
   //   {

   //      hicon = hiconSmall;

   //   }
   //   if (!hiconSmall)
   //   {

   //      hiconSmall = hicon;

   //   }
   //   if (!hicon || !hiconSmall)
   //   {

   //      return false;

   //   }

   //   //SetLastError(0);
   //   {
   //      //HWND hwnd = ::as_HWND(this->operating_system_window());
   //      user_interaction()->post_message(WM_SETICON, ICON_SMALL, (LPARAM)hiconSmall);
   //      //auto lasterror = ::windows::get_last_error();
   //      //information() << "ICON_BIT_SMALLER" << dwLastError;
   //   }
   //   //SetLastError(0);
   //   {
   //     // HWND hwnd = ::as_HWND(this->operating_system_window());
   //      user_interaction()->post_message(WM_SETICON, ICON_BIG, (LPARAM)hicon);
   //      //::SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hicon);
   //      //auto lasterror = ::windows::get_last_error();

   //      //information() << "ICON_LARGER" << dwLastError;
   //   }
   //   SetLastError(0);

   //   return true;

   //}


   //void window::set_wm_class(const ::scoped_string & scopedstr)
   //{

   //   //      m_strWMClass = psz;
   //   //
   //   //      xdisplay d(display());
   //   //
   //   //      XClassHint classHint;
   //   //
   //   //      classHint.res_name = m_strWMClass;
   //   //
   //   //      classHint.res_class = m_strWMClass;
   //   //
   //   //      XSetClassHint(display(), window(), &classHint);

   //}


   //::i32 window::map_window()
   //{

   //   //      ::i32 i = 0;
   //   //
   //   //      {
   //   //
   //   //         windowing_output_debug_string("\nwindow::map_window");
   //   //
   //   //         xdisplay d(display());
   //   //
   //   //         i = XMapWindow(display(), window());
   //   //
   //   //      }
   //   //
   //   //#ifndef RASPBIAN
   //   //
   //   //      if (g_psncontext != nullptr)
   //   //      {
   //   //
   //   //         sn_launchee_context_complete(g_psncontext);
   //   //
   //   //         g_psncontext = nullptr;
   //   //
   //   //      }
   //   //
   //   //#endif // RASPBIAN
   //   //
   //   //      windowing_output_debug_string("\nwindow::map_window END");

   //   return 0;

   //}


   //::i32 window::unmap_window(bool bWithdraw)
   //{

   //   //windowing_output_debug_string("\nwindow::unmap_window");

   //   //xdisplay d(display());

   //   //::i32 i;

   //   //if (bWithdraw)
   //   //{

   //   //   i = XWithdrawWindow(display(), window(), m_iScreen);

   //   //}
   //   //else
   //   //{

   //   //   i = XUnmapWindow(display(), window());

   //   //}

   //   //windowing_output_debug_string("\nwindow::unmap_window END");

   //   //return i;

   //}


   //oswindow_dataptra * window::s_pdataptra = nullptr;


   //::parallelization::mutex * window::s_pmutex = nullptr;


   //::i32 oswindow_find_message_only_window(::user::window * pimpl)
   //{

   //   if (pimpl == nullptr)
   //      return -1;

   //   single_lock slOsWindow(window::s_pmutex, true);

   //   for (::i32 i = 0; i < ::window::s_pdataptra->get_count(); i++)
   //   {

   //      if (::window::s_pdataptra->element_at(i)->m_bMessageOnlyWindow
   //         && ::window::s_pdataptra->element_at(i)->m_pwindow == pimpl)
   //      {

   //         return i;

   //      }

   //   }

   //   return -1;

   //}

   //::i32 oswindow_find(Display * pdisplay, Window window)
   //{

   //   single_lock slOsWindow(::window::s_pmutex, true);

   //   for (::i32 i = 0; i < ::window::s_pdataptra->get_count(); i++)
   //   {
   //      if (!::window::s_pdataptra->element_at(i)->m_bMessageOnlyWindow
   //         && ::window::s_pdataptra->element_at(i)->m_osdisplay->display() == pdisplay
   //         && ::window::s_pdataptra->element_at(i)->m_window == window)
   //      {
   //         return i;
   //      }
   //   }

   //   return -1;

   //}

   //::i32 oswindow_find(Window window)
   //{

   //   single_lock slOsWindow(::window::s_pmutex, true);

   //   for (::i32 i = 0; i < ::window::s_pdataptra->get_count(); i++)
   //   {
   //      if (!::window::s_pdataptra->element_at(i)->m_bMessageOnlyWindow
   //         && ::window::s_pdataptra->element_at(i)->m_window == window)
   //      {
   //         return i;
   //      }
   //   }

   //   return -1;

   //}


   //window * oswindow_get_message_only_window(::user::window * puserinteraction)
   //{

   //   if (puserinteraction == nullptr)
   //   {

   //      return nullptr;

   //   }

   //   single_lock slOsWindow(::window::s_pmutex, true);

   //   iptr iFind = oswindow_find_message_only_window(puserinteraction);

   //   if (iFind >= 0)
   //   {

   //      return ::window::s_pdataptra->element_at(iFind);

   //   }

   //   ::window * pdata = ___new window;

   //   pdata->m_bMessageOnlyWindow = true;
   //   pdata->m_window = None;
   //   pdata->m_pwindow = puserinteraction;
   //   pdata->m_osdisplay = nullptr;
   //   pdata->m_parent = 0;
   //   pdata->m_pmq = puserinteraction->puserinteraction->user_thread()->aaa_get_message_queue();

   //   ::window::s_pdataptra->add(pdata);

   //   return pdata;

   //}


   //window * oswindow_defer_get(Display * pdisplay, Window window)
   //{

   //   single_lock slOsWindow(::window::s_pmutex, true);

   //   iptr iFind = oswindow_find(pdisplay, window);

   //   if (iFind < 0)
   //   {

   //      return nullptr;

   //   }

   //   return ::window::s_pdataptra->element_at(iFind);

   //}


   //window *
   //   oswindow_get(Display * pdisplay, Window window, Visual * pvisual, ::i32 iDepth, ::i32 iScreen, Colormap colormap)
   //{

   //   single_lock slOsWindow(::window::s_pmutex, true);

   //   iptr iFind = oswindow_find(pdisplay, window);

   //   if (iFind >= 0)
   //   {

   //      return ::window::s_pdataptra->element_at(iFind);

   //   }

   //   ::window * pdata = ___new ::window;

   //   pdata->m_bMessageOnlyWindow = false;
   //   pdata->m_osdisplay = osdisplay_get(pdisplay);
   //   pdata->m_window = window;

   //   if (pvisual != nullptr)
   //   {

   //      pdata->m_visual = *pvisual;

   //   }

   //   pdata->m_iDepth = iDepth;
   //   pdata->m_iScreen = iScreen;
   //   pdata->m_colormap = colormap;
   //   pdata->m_parent = 0;

   //   ::window::s_pdataptra->add(pdata);

   //   return pdata;

   //}


   //void x11_on_start_session()
   //{

   //   Display * dpy = x11_get_display();
   //
   //   g_oswindowDesktop = oswindow_get(dpy, DefaultRootWindow(dpy));
   //
   //   g_oswindowDesktop->m_pwindow = nullptr;
   //
   //   XSelectInput(g_oswindowDesktop->display(), g_oswindowDesktop->window(), StructureNotifyMask);
   //
   //}


   /*window * oswindow_get(Window window)
   {

      single_lock slOsWindow(::window::s_pmutex, true);

      iptr iFind = oswindow_find(window);

      if (iFind < 0)
      {

         return nullptr;

      }

      return ::window::s_pdataptra->element_at(iFind);

   }*/


   //bool window::bamf_set_icon()
   //{

   //   ::linux::desktop_file file;

   //   file.bamf_set_icon(this);

   //   return true;

   //}


   //::i32 window::x_change_property(Atom property, Atom type, ::i32 format, ::i32 mode, const ::u8 * data,
   //   ::i32 nelements)
   //{

   //   return XChangeProperty(display(), window(), property, type, format, mode, data, nelements);

   //}


   //Atom window::intern_atom(const ::scoped_string & scopedstrAtomName, bool bCreate)
   //{

   //   return m_osdisplay->intern_atom(pszAtomName, bCreate);

   //}


   //Atom window::intern_atom(e_net_wm_state estate, bool bCreate)
   //{

   //   return m_osdisplay->intern_atom(estate, bCreate);

   //}

   //
   //   bool window::set_icon(::image::image * pimage)
   //   {
   //
   //      // http://stackoverflow.com/questions/10699927/xlib-argb-window-icon
   //      // http://stackoverflow.com/users/432509/ideasman42
   //
   //#if 0
   //
   //      ::u32 buffer[] =
   //      {
   //         16, 16,
   //         4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 338034905, 3657433343, 0, 184483840, 234881279, 3053453567, 3221225727, 1879048447, 0, 0, 0, 0, 0, 0, 0, 1224737023, 3305111807, 3875537151,0, 0, 2063597823, 1291845887, 0, 67109119, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 50266112, 3422552319, 0, 0, 3070230783, 2063597823, 2986344703, 771752191, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3422552319, 0, 0, 3372220671, 1509949695, 704643327, 3355443455, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 3422552319, 0, 134152192, 3187671295, 251658495, 0, 3439329535, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3422552319, 0, 0, 2332033279, 1342177535, 167772415, 3338666239, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 3422552319, 0, 0, 436207871, 3322085628, 3456106751, 1375731967, 4278255360, 4026597120, 3758161664, 3489726208, 3204513536, 2952855296, 2684419840, 2399207168, 2130771712, 1845559040, 1593900800, 1308688128, 1040252672, 755040000, 486604544, 234946304, 4278255360, 4043374336, 3774938880, 3506503424, 3221290752, 2952855296, 2667642624, 2399207168, 2130771712, 1862336256, 1627453957, 1359017481, 1073805064, 788591627, 503379721, 218169088, 4278255360, 4043374336, 3758161664, 3506503424, 3221290752, 2952855296, 2684419840, 2415984384, 2130771712, 1862336256, 1577123584, 1308688128, 1040252672, 755040000, 486604544, 218169088, 4278190335, 4026532095, 3758096639, 3489661183, 3221225727, 2952790271, 2667577599, 2415919359, 2130706687, 1862271231, 1593835775, 1325400319, 1056964863, 771752191, 520093951, 234881279, 4278190335, 4026532095, 3758096639, 3489661183, 3221225727, 2952790271, 2667577599, 2415919359, 2130706687, 1862271231, 1593835775, 1325400319, 1056964863, 771752191, 503316735, 234881279, 4278190335, 4026532095, 3758096639, 3489661183, 3221225727, 2952790271, 2684354815, 2399142143, 2130706687, 1862271231, 1593835775, 1325400319, 1040187647, 771752191, 520093951, 234881279, 4294901760, 4043243520, 3774808064, 3506372608, 3221159936, 2952724480, 2684289024, 2399076352, 2147418112, 1862205440, 1593769984, 1308557312, 1040121856, 771686400, 503250944, 234815488, 4294901760, 4060020736, 3758030848, 3506372608, 3221159936, 2952724480, 2684289024, 2415853568, 2130640896, 1862205440, 1593769984, 1308557312, 1040121856, 771686400, 503250944, 234815488, 4294901760, 4043243520, 3774808064, 3489595392, 3237937152, 2952724480, 2684289024, 2415853568, 2147418112, 1862205440, 1593769984, 1325334528, 1056899072, 788463616, 503250944, 234815488,
   //         32, 32,
   //         4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 0, 0, 0, 0, 0, 0, 0, 0, 268369920, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 1509949695, 3120562431, 4009754879, 4194304255, 3690987775, 2130706687, 83886335, 0, 50331903, 1694499071, 3170894079, 3992977663, 4211081471, 3657433343, 1879048447, 16777471, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3087007999, 2281701631, 1191182591, 1040187647, 2030043391, 4127195391, 2566914303, 0, 16777471, 3254780159, 2181038335, 1191182591, 973078783, 2030043391,4177527039, 2130706687, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 0, 0, 0, 0, 2214592767, 4093640959, 0, 0, 0, 0, 0, 0, 0, 2298478847, 3909091583, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2214592767, 3607101695, 0, 0, 0, 0, 0, 0, 0, 1946157311, 4093640959, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 0, 536871167, 1191182591, 2281701631,3019899135, 637534463, 0, 0, 0, 100597760, 251592704, 33488896, 0, 3321889023, 2919235839, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2550137087, 4278190335, 4278190335, 3405775103, 570425599, 0, 0, 0, 0, 0, 0, 2046820607, 4043309311, 620757247, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 33488896, 0, 0, 218104063, 1291845887, 3841982719, 3388997887, 0, 0, 0, 0, 0, 1996488959, 4093640959, 1073742079, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1761607935, 4278190335, 150995199, 0, 0, 67109119, 2550137087, 3909091583, 889192703, 0, 0, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 0, 0, 0, 0, 2181038335, 3925868799, 0, 0, 218104063, 3070230783, 3623878911, 570425599, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 805306623, 3288334591, 1795162367, 1040187647, 1023410431, 2231369983, 4211081471, 1694499071, 0, 369099007, 3456106751, 3825205503, 1174405375, 872415487, 872415487, 872415487, 872415487, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4293984270, 2046951677, 3422552319, 4110418175, 4177527039, 3405775103, 1409286399, 0, 0, 1409286399, 4278190335, 4278190335, 4278190335, 4278190335, 4278190335, 4278190335, 4278190335, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760,4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 4294901760, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4278255360, 4144037632, 4009819904, 3875602176, 3741384448, 3607166720, 3472948992, 3338731264, 3204513536, 3053518592, 2936078080, 2801860352, 2650865408, 2516647680, 2382429952, 2264989440, 2113994496, 1996553984, 1862336256, 1728118528, 1577123584, 1459683072, 1325465344, 1191247616, 1040252672, 922812160, 771817216, 637599488, 503381760, 385941248, 234946304, 100728576, 4278255360, 4144037632, 4009819904, 3875602176, 3724607232, 3607166720, 3472948992, 3338731264, 3204513536, 3070295808, 2936078080, 2801860352, 2667642624, 2516647680, 2399207168, 2264989440, 2130771712, 1996553984, 1845559040, 1728118528, 1593900800, 1459683072, 1308688128, 1191247616, 1057029888, 922812160, 788594432, 637599488, 503381760, 369164032, 234946304, 117505792, 4278255360, 4144037632, 4009819904, 3875602176, 3741384448, 3607166720, 3472948992, 3338731264, 3204513536, 3053518592, 2919300864, 2801860352, 2650865408, 2533424896, 2399207168, 2264989440, 2113994496, 1996553984, 1862336256, 1728118528,1593900800, 1459683072, 1325465344, 1191247616, 1040252672, 906034944, 771817216, 654376704, 503381760, 369164032, 234946304, 117505792, 4278255360, 4144037632, 4009819904, 3858824960, 3741384448, 3607166720, 3472948992, 3338731264, 3204513536, 3070295808, 2936078080, 2801860352, 2667642624, 2533424896, 2382429952, 2264989440, 2130771712, 1979776768, 1862336256, 1728118528, 1577123584, 1442905856, 1325465344, 1191247616, 1040252672, 922812160, 771817216, 637599488, 503381760, 369164032, 234946304, 100728576, 4278255360, 4144037632, 4009819904, 3875602176, 3741384448, 3607166720, 3472948992, 3338731264, 3204513536, 3070295808, 2919300864, 2801860352, 2667642624, 2533424896, 2399207168, 2264989440, 2113994496, 1996553984, 1862336256, 1728118528, 1593900800, 1442905856, 1342241795, 1174470400, 1057029888, 906034944, 788594432, 654376704, 503381760, 385941248, 251723520, 100728576, 4278190335, 4160749823, 4026532095, 3892314367, 3741319423, 3623878911, 3472883967, 3338666239, 3221225727, 3070230783, 2952790271, 2818572543, 2667577599, 2533359871, 2399142143, 2264924415, 2147483903, 1996488959, 1862271231, 1728053503, 1593835775, 1459618047, 1325400319, 1191182591, 1056964863, 922747135, 788529407, 654311679, 520093951,385876223, 251658495, 117440767, 4278190335, 4160749823, 4026532095, 3892314367, 3741319423, 3623878911, 3489661183, 3355443455, 3221225727, 3087007999, 2936013055, 2801795327, 2667577599, 2533359871, 2399142143, 2281701631, 2130706687, 1996488959, 1862271231, 1728053503, 1593835775,1459618047, 1325400319, 1191182591, 1056964863, 922747135, 788529407, 654311679, 520093951, 385876223, 234881279, 100663551, 4278190335, 4160749823, 4026532095, 3892314367, 3758096639, 3623878911, 3489661183, 3355443455, 3221225727, 3087007999, 2936013055, 2801795327, 2667577599, 2550137087, 2415919359, 2264924415, 2130706687, 1996488959, 1862271231, 1728053503, 1593835775, 1459618047, 1325400319, 1191182591, 1056964863, 922747135, 788529407, 654311679, 503316735, 369099007, 251658495, 100663551, 4278190335, 4160749823, 4026532095, 3892314367, 3758096639, 3623878911, 3489661183, 3355443455, 3204448511, 3087007999, 2936013055, 2818572543, 2667577599, 2533359871, 2399142143, 2264924415, 2130706687, 1996488959, 1879048447, 1728053503, 1593835775, 1459618047, 1325400319, 1191182591, 1056964863, 922747135, 788529407, 654311679, 520093951, 385876223, 251658495, 117440767, 4278190335, 4160749823, 4026532095, 3892314367, 3758096639, 3623878911, 3489661183, 3355443455, 3221225727, 3087007999, 2952790271, 2818572543, 2667577599, 2533359871, 2399142143, 2264924415, 2147483903, 2013266175, 1862271231, 1744830719, 1610612991, 1476395263, 1342177535, 1191182591, 1056964863, 922747135, 788529407, 654311679, 520093951, 385876223, 251658495, 100663551, 4294901760, 4160684032, 4026466304, 3909025792, 3774808064, 3623813120, 3489595392, 3355377664, 3237937152, 3103719424, 2952724480, 2818506752, 2684289024, 2550071296, 2415853568, 2281635840, 2147418112, 2013200384, 1878982656, 1744764928, 1593769984, 1476329472,1325334528, 1207894016, 1056899072, 939458560, 788463616, 654245888, 520028160, 385810432, 251592704, 117374976, 4294901760, 4177461248, 4043243520, 3909025792, 3774808064, 3640590336, 3506372608, 3355377664, 3221159936, 3086942208, 2952724480, 2818506752, 2701066240, 2550071296, 2415853568, 2281635840, 2147418112, 2013200384, 1878982656, 1727987712, 1610547200, 1476329472, 1325334528, 1191116800, 1073676288, 922681344, 788463616, 654245888, 520028160, 385810432, 251592704, 100597760, 4294901760, 4177461248, 4043243520, 3909025792, 3774808064, 3640590336, 3489595392, 3372154880, 3237937152, 3103719424, 2952724480, 2818506752, 2700935170, 2550071296, 2415853568, 2281635840, 2147418112, 2013200384, 1878982656, 1744764928, 1610547200, 1459552256, 1342111744, 1191116800, 1056899072, 922681344, 788463616, 671023104, 520028160, 385810432, 251592704, 100597760, 4294901760, 4177461248, 4043243520, 3909025792, 3774808064, 3640590336, 3489595392, 3372154880, 3237937152, 3086942208, 2969501696, 2818506752, 2684289024, 2550071296, 2432630784, 2281635840, 2147418112, 2013200384, 1862205440, 1744764928, 1610547200, 1476329472, 1342111744, 1191116800, 1056899072, 922681344, 788463616, 654245888, 520028160, 385810432, 251592704, 117374976, 4294901760, 4177461248, 4043243520, 3909025792, 3774808064, 3623813120, 3506372608, 3372154880, 3237937152, 3103719424, 2952724480, 2835283968, 2684289024, 2550071296, 2432630784, 2281635840, 2147418112, 2046492676, 1862205440, 1744764928, 1610547200, 1476329472, 1342111744,1207894016, 1056899072, 939458560, 788463616, 654245888, 536281096, 385810432, 251592704, 134152192,
   //      };
   //
   //      xdisplay d(display());
   //
   //      ::i32 iScreen = DefaultScreen(d);
   //
   //      Atom net_wm_icon = d.intern_atom("_NET_WM_ICON", False);
   //
   //      Atom cardinal = d.intern_atom("CARDINAL", False);
   //
   //      ::i32 length = 2 + 16 * 16 + 2 + 32 * 32;
   //
   //      ::i32 status = XChangeProperty(d, w->window(), net_wm_icon, cardinal, 32, PropModeReplace, (const ::u8 *)buffer, length);
   //
   //      if (status != 0)
   //      {
   //
   //         return false;
   //
   //      }
   //
   //#elif 1
   //
   //      auto d1 = create_image({ 32, 32 });
   //
   //      if (!::is_ok(d1))
   //      {
   //
   //         return false;
   //
   //      }
   //
   //      d1->g()->set_interpolation_mode(::draw2d::e_interpolation_mode_high_quality_bicubic);
   //
   //      d1->g()->stretch(d1->rectangle(), pdraw2dgraphicsImage, pimage->rectangle());
   //
   //      memory m(puserinteraction->get_application());
   //
   //      ::i32 length = 2 + d1->area();
   //
   //      m.set_size(length * 4);
   //
   //      ::u32 * pcr = (::u32 *)m.get_data();
   //
   //      pcr[0] = d1->width();
   //
   //      pcr[1] = d1->height();
   //
   //      ::i32 c = d1->area();
   //
   //      for (::i32 i = 0; i < c; i++)
   //      {
   //
   //         pcr[i + 2] = d1->colorref()[i];
   //
   //      }
   //
   //      windowing_output_debug_string("\nwindow::set_icon");
   //
   //      xdisplay d(display());
   //
   //      Atom net_wm_icon = intern_atom("_NET_WM_ICON", False);
   //
   //      Atom cardinal = intern_atom("CARDINAL", False);
   //
   //      ::i32 status = x_change_property(net_wm_icon, cardinal, 32, PropModeReplace, (const ::u8 *)pcr, length);
   //
   //      if (status == BadAlloc)
   //      {
   //
   //
   //      }
   //      else if (status != 0)
   //      {
   //
   //         return false;
   //
   //      }
   //
   //      windowing_output_debug_string("\nwindow::set_icon END");
   //
   //      fflush(stdout);
   //
   //#else
   //
   //      image d1(w->puserinteraction->create_new, this);
   //
   //      if (!d1->create(24, 24))
   //      {
   //
   //         return false;
   //
   //      }
   //
   //      d1->get_graphics()->set_interpolation_mode(e_interpolation_mode_high_quality_bicubic);
   //
   //      d1->get_graphics()->StretchBlt(0, 0, d1.width(), d1.height(), i32_point->get_graphics(), 0, 0, point.width(), point.height());
   //
   //      image d2(w->puserinteraction->create_new, this);
   //
   //      if (!d2->create(54, 54))
   //      {
   //
   //         return false;
   //
   //      }
   //
   //      d2->get_graphics()->set_interpolation_mode(e_interpolation_mode_high_quality_bicubic);
   //
   //      d2->get_graphics()->StretchBlt(0, 0, d2.width(), d2.height(), i32_point->get_graphics(), 0, 0, point.width(), point.height());
   //
   //      memory m(w->puserinteraction->get_application());
   //
   //      ::i32 length = 2 + d1->area() + 2 + d2->area();
   //
   //      m.set_size(length * 4);
   //
   //      ::u32 * pcr = (::u32 *)m.get_data();
   //
   //      pcr[0] = d1.width();
   //
   //      pcr[1] = d1.height();
   //
   //      ::i32 c = d1->area();
   //
   //      for (::i32 i = 0; i < c; i++)
   //      {
   //
   //         pcr[i + 2] = d1->m_pcolorref[i];
   //
   //      }
   //
   //      memsize o;
   //
   //      o = 2 + d1->area();
   //
   //      pcr[o] = d2.width();
   //
   //      pcr[o + 1] = d2.height();
   //
   //      c = d2->area();
   //
   //      for (::i32 i = 0; i < c; i++)
   //      {
   //
   //         pcr[i + o + 2] = d2->m_pcolorref[i];
   //
   //      }
   //
   //      Display * display = w->display();
   //
   //      Atom net_wm_icon = XInternAtom(display, "_NET_WM_ICON", False);
   //
   //      Atom cardinal = XInternAtom(display, "CARDINAL", False);
   //
   //      ::i32 status = XChangeProperty(display, w->window(), net_wm_icon, cardinal, 32, PropModeReplace, (const ::u8 *)pcr, length);
   //
   //      if (status != 0)
   //      {
   //
   //         //file_system()->put_contents("/home/camilo/window.txt", ::as_string((::i32)w->window()));
   //         return false;
   //
   //      }
   //#endif
   //      return true;
   //
   //   }
   //

   //::i32 window::store_name(const ::scoped_string & scopedstr)
   //{

   //   windowing_output_debug_string("\nwindow::store_name");

   //   xdisplay d(display());

   //   ::i32 i = XStoreName(display(), window(), psz);

   //   windowing_output_debug_string("\nwindow::store_name END");

   //   return i;

   //}


   //::i32 window::select_input(::i32 iInput)
   //{

   //   windowing_output_debug_string("\nwindow::select_input");

   //   xdisplay d(display());

   //   ::i32 i = XSelectInput(display(), window(), iInput);

   //   windowing_output_debug_string("\nwindow::select_input END");

   //   return i;

   //}


   //::i32 window::select_all_input()
   //{

   //   windowing_output_debug_string("\nwindow::select_all_input");

   //   xdisplay d(display());

   //   ::i32 i = select_input(ExposureMask | ButtonPressMask);

   //   windowing_output_debug_string("\nwindow::select_all_input");

   //   return i;

   //}


   //void window::destroy()
   //{


   //   WNDPROC pfnWndProc = WNDPROC(::GetWindowLongPtr(::as_HWND(this->operating_system_window()), GWLP_WNDPROC));

   //   if (WNDPROC(::GetWindowLongPtr(::as_HWND(this->operating_system_window()), GWLP_WNDPROC)) == pfnWndProc)
   //   {

   //      WNDPROC pfnSuper = *GetSuperWndProcAddr();

   //      if (pfnSuper != nullptr)
   //      {

   //         ::SetWindowLongPtr(::as_HWND(this->operating_system_window()), GWLP_WNDPROC, reinterpret_cast<iptr>(pfnSuper));

   //      }

   //   }

   //   this->windowing()->erase_window(this);

   //   set_hwnd(nullptr);

   //   //if (!::is_null(this))
   //   //{

   //   //   oswindow_erase(display(), window());

   //   //}

   //   //m_pimpl2.release();

   //   ::windowing::window::destroy();

   //}
   //void window::destroy()
   //{


   //   WNDPROC pfnWndProc = WNDPROC(::GetWindowLongPtr(::as_HWND(this->operating_system_window()), GWLP_WNDPROC));

   //   if (WNDPROC(::GetWindowLongPtr(::as_HWND(this->operating_system_window()), GWLP_WNDPROC)) == pfnWndProc)
   //   {

   //      WNDPROC pfnSuper = *GetSuperWndProcAddr();

   //      if (pfnSuper != nullptr)
   //      {

   //         ::SetWindowLongPtr(::as_HWND(this->operating_system_window()), GWLP_WNDPROC, reinterpret_cast<iptr>(pfnSuper));

   //      }

   //   }

   //   this->windowing()->erase_window(this);

   //   set_hwnd(nullptr);

   //   //if (!::is_null(this))
   //   //{

   //   //   oswindow_erase(display(), window());

   //   //}

   //   //m_pimpl2.release();

   //   ::windowing::window::destroy();

   //}


   //::windowing::window * window::get_parent() const
   //{

   //   auto oswindow = get_parent_oswindow();

   //   auto pwindow = win32_windowing()->window(oswindow);

   //   return pwindow;

   //}


   //oswindow window::get_parent_oswindow() const
   //{

   //   auto hwnd = ::as_HWND(this->operating_system_window());

   //   auto hwndParent = ::GetParent(hwnd);

   //   auto oswindowParent = __oswindow(hwndParent);

   //   return oswindowParent;

   //}


   void window::set_parent(::windowing::window *pwindowParent)
   {

      auto hwnd = ::as_HWND(this->operating_system_window());

      HWND hwndParent = nullptr;

      if (::is_set(pwindowParent))
      {

         hwndParent = as_HWND(pwindowParent->operating_system_window());

      }

      if (!::SetParent(hwnd, hwndParent))
      {

         //return ::error_failed;

         throw ::exception(error_failed);

      }

      //return ::success;

   }


   bool window::_configure_window_unlocked(const class ::zorder &zorder, const ::user::activation &useractivation,
                                           bool bNoZorder, ::e_display edisplay)
   {

      auto iShowWindow = windows::show_window(edisplay, useractivation);

      HWND hwnd = ::as_HWND(this->operating_system_window());

      //if (iShowWindow == SW_MAXIMIZE)
      //{

      //   if (_get_ex_style() & WS_EX_LAYERED)
      //   {

      //      iShowWindow = SW_NORMAL;

      //   }

      //}

      if (iShowWindow == SW_MAXIMIZE)
      {


         ::ShowWindow(hwnd, iShowWindow);

      }
      //{

      //   //return ::error_failed;

      //   throw ::exception(error_failed);

      //}

      ////return ::success;

      if (useractivation & ::user::e_activation_set_popup
          || useractivation & ::user::e_activation_for_context_menu)
      {

         _modify_style(0, WS_POPUP);

      }

      if (useractivation & ::user::e_activation_set_foreground)
      {

         ::SetForegroundWindow(hwnd);

         ::BringWindowToTop(hwnd);

      }


      return true;

   }


   void window::full_screen(const ::i32_rectangle &rectangle)
   {

      //::i32_rectangle rBest;

      //::i32 iMonitor = best_xinerama_monitor(puserinteraction, rectangle, rBest);

      //windowing_output_debug_string("\n::window::full_screen 1");

      //xdisplay d(display());

      //if (d.is_null())
      //{

      //   windowing_output_debug_string("\n::window::full_screen 1.1");

      //   return;

      //}

      //XWindowAttributes attr;

      //if (!XGetWindowAttributes(display(), window(), &attr))
      //{

      //   windowing_output_debug_string("\n::window::full_screen 1.2");

      //   fflush(stdout);

      //   return;

      //}

      //::i32_rectangle rWindow;

      //rWindow.left = attr.x;
      //rWindow.top = attr.y;
      //rWindow.right = attr.x + attr.width;
      //rWindow.bottom = attr.y + attr.height;

      //if (rBest != rWindow)
      //{

      //   puserinteraction->place(rBest);

      //   XMoveResizeWindow(d, m_window, rBest.left, rBest.top, rBest.width(), rBest.height());

      //}

      //if (attr.map_state == IsImpactable)
      //{

      //   mapped_net_state_raw(true, d, window(), m_iScreen, intern_atom(net_wm_state_fullscreen, false), 0);

      //}
      //else
      //{

      //   unmapped_net_state_raw(d, window(), intern_atom(net_wm_state_fullscreen, false), 0);

      //   XMapWindow(display(), window());

      //}

      //windowing_output_debug_string("\n::window::full_screen 2");

      //::fflush(stdout);

      //return ::success;

   }


   //void window::_user_post(const ::procedure & procedure)
   //{

   //   user_interaction()->_user_post(procedure);

   //}


   //void window::_main_post(const ::procedure & procedure)
   //{

   //   user_interaction()->_main_post(procedure);

   //}


   void window::exit_iconify()
   {

      //xdisplay d(display());

      //if (d.is_null())
      //{

      //   windowing_output_debug_string("\n::window::exit_iconify 1.1");

      //   return;

      //}

      //XWindowAttributes attr;

      //if (!XGetWindowAttributes(display(), window(), &attr))
      //{

      //   windowing_output_debug_string("\n::window::exit_full_screen 1.2");

      //   fflush(stdout);

      //   return;

      //}

      //if (attr.map_state == IsImpactable)
      //{

      //   mapped_net_state_raw(false, d, window(), m_iScreen, intern_atom(net_wm_state_hidden, false), 0);

      //}

      //return ::success;

   }


   void window::exit_full_screen()
   {

      //xdisplay d(display());

      //if (d.is_null())
      //{

      //   windowing_output_debug_string("\n::window::exit_full_screen 1.1");

      //   return;

      //}

      //XWindowAttributes attr;

      //if (!XGetWindowAttributes(display(), window(), &attr))
      //{

      //   windowing_output_debug_string("\n::window::exit_full_screen 1.2");

      //   fflush(stdout);

      //   return;

      //}

      //if (attr.map_state == IsImpactable)
      //{

      //   mapped_net_state_raw(false, d, window(), m_iScreen, intern_atom("_NET_WM_STATE_FULLSCREEN", false), 0);

      //}

      //return ::success;

   }


   void window::exit_zoomed()
   {

      //synchronous_lock synchronouslock(x11_mutex());

      //xdisplay d(display());

      //if (d.is_null())
      //{

      //   windowing_output_debug_string("\n::window::exit_zoomed 1.1");

      //   return;

      //}

      //XWindowAttributes attr;

      //if (!XGetWindowAttributes(display(), window(), &attr))
      //{

      //   windowing_output_debug_string("\n::window::exit_zoomed 1.2");

      //   fflush(stdout);

      //   return;

      //}

      //if (attr.map_state == IsImpactable)
      //{

      //   mapped_net_state_raw(false, d, window(), m_iScreen,
      //      intern_atom("_NET_WM_STATE_MAXIMIZED_HORZ", false),
      //      intern_atom("_NET_WM_STATE_MAXIMIZED_VERT", false));

      //}

      //return ::success;

   }


   void window::set_keyboard_focus()
   {

      information() << "set_keyboard_focus";

      HWND hwnd = ::as_HWND(this->operating_system_window());

      HWND hwndThreadPreviousFocus = ::SetFocus(hwnd);

      //{
      //
      //   DWORD lasterror = ::GetLastError();
      //   //return ::error_failed;

      //   if (lasterror != NO_ERROR)
      //   {

      //      throw ::exception(error_failed);

      //   }

      //}

      //return ::success;

   }


   //::pointer<window>window::get_active_window()
   //{

   //   throw ::interface_only();

   //   return nullptr;

   //}


   void window::set_active_window()
   {

      information() << "set_active_window";

      auto hwnd = ::as_HWND(this->operating_system_window());

      if (!::SetActiveWindow(hwnd))
      {

         //return ::error_failed;

         information() << "failed to window::set_active_window";

         //throw ::exception(error_failed);

      }

      //return ::success;

   }


   void window::bring_to_front()
   {

      HWND hwnd = ::as_HWND(this->operating_system_window());

      if (!::BringWindowToTop(hwnd))
      {

         //return ::error_failed;

         throw ::exception(error_failed);

      }

      //return ::success;

   }


   void window::switch_to_this_window(bool b)
   {

      HWND hwnd = ::as_HWND(this->operating_system_window());

      ::SwitchToThisWindow(hwnd, b ? TRUE : FALSE);

   }


   void window::set_mouse_capture()
   {

      ::win32::acme::windowing::window::set_mouse_capture();

   }


   void window::release_mouse_capture()
   {

      ::win32::acme::windowing::window::release_mouse_capture();

   }


   bool window::has_mouse_capture()
   {

      return ::win32::acme::windowing::window::has_mouse_capture();

   }


   bool window::has_keyboard_focus()
   {

      auto itask = get_itask();

      GUITHREADINFO info = {};

      info.cbSize = sizeof(GUITHREADINFO);

      HWND hwndFocus;

      if (GetGUIThreadInfo((DWORD)itask.m_i, &info))
      {

         hwndFocus = info.hwndFocus;

      }
      else
      {

         hwndFocus = ::GetFocus();

      }

      if (hwndFocus == _HWND())
      {

         if (::GetForegroundWindow() == hwndFocus)
         {

            return true;

         }

      }

      return false;

   }


   bool window::is_active_window()
   {

      itask itask;

      auto puserinteraction = user_interaction();

      if (puserinteraction && puserinteraction->user_thread())
      {

         itask = puserinteraction->user_thread()->get_itask();

      }

      GUITHREADINFO info = {};

      info.cbSize = sizeof(GUITHREADINFO);

      HWND hwndActive;

      if (GetGUIThreadInfo((DWORD)itask.m_i, &info))
      {

         hwndActive = info.hwndActive;

      }
      else
      {

         hwndActive = ::GetActiveWindow();

      }

      if (hwndActive == _HWND())
      {

         return true;

      }

      //auto puserinteraction = psystem->ui_from_handle(oswindowActive);

      //if (::is_set(puserinteraction))
      //{

      //   if (puserinteraction->user_thread() == puserinteraction->user_thread())
      //   {

      //      if (puserinteraction->m_ewindowflag & e_window_flag_satellite_window)
      //      {

      //         return true;

      //      }

      //   }

      //}

      return false;

   }


   //void window::start_destroying_window()
   //{

   //   if (!m_bUserImplCreated)
   //   {

   //      return;

   //   }

   //   m_bUserImplCreated = false;

   ////   if (m_puserinteraction == nullptr && !m_bDestroyImplOnly)
   ////   {

   ////      return;

   ////   }

   ////   //::pointer<::windowing::window>pimplThis = this;

   ////   //::pointer<::user::interaction>puiThis = m_puserinteraction;

   ////   //if (puiThis)
   ////   //{

   ////   //   try
   ////   //   {

   ////   //      puiThis->send_message(::user::e_message_destroy);

   ////   //   }
   ////   //   catch (...)
   ////   //   {

   ////   //   }

   ////   //   try
   ////   //   {

   ////   //      puiThis->send_message(::user::e_message_non_client_destroy);

   ////   //   }
   ////   //   catch (...)
   ////   //   {

   ////   //   }

   ////   //}

   ////   ////return true;

   ////}


   void window::destroy_window()
   {

      if (has_destroying_flag())
      {

         return;

      }

      ::string strType = ::platform::type(m_pacmeuserinteraction).name();

      set_destroying_flag();

      main_sendø()
         << [this, strType]()
         {

            auto hwnd = ::as_HWND(this->operating_system_window());

            if (::IsWindowVisible(hwnd))
            {

               ::ShowWindow(hwnd, SW_HIDE);

            }

            if (m_pgraphicsthread)
            {

               m_pgraphicsthread->stop_task();

            }

            if (!::DestroyWindow(hwnd))
            {

               auto lasterror = ::windows::get_last_error();
               //return ::error_failed;

               throw ::exception(error_failed);

            }

            //return ::success;

            ::windowing::window::destroy_window();

         };

   }


   //void window::show_window(const ::e_display & edisplay, const ::user::e_activation & useractivation)
   //{

   //   ::i32 nCmdShow = windows_show_window(edisplay, useractivation);

   //   if(!::XXXShowWindow(::as_HWND(this->operating_system_window()), nCmdShow))
   //   {

   //      return ::error_failed;

   //   }

   //   return ::success;

   //}




   bool window::_set_window_position_unlocked(
      const class ::zorder &zorderParam,
      ::i32 xParam,
      ::i32 yParam,
      ::i32 cxParam,
      ::i32 cyParam,
      const ::user::activation &useractivationParam,
      bool bNoZorderParam,
      bool bNoMoveParam,
      bool bNoSizeParam,
      ::e_display edisplayParam)
   {

      if (!is_window())
      {

         return false;

      }

      auto puserinteraction = user_interaction();

      auto hwnd = ::as_HWND(this->operating_system_window());
      auto zorder = zorderParam;
      auto x = xParam;
      auto y = yParam;
      auto cx = cxParam;
      auto cy = cyParam;
      auto useractivation = useractivationParam;
      auto bNoZorder = bNoZorderParam;
      auto bNoMove = bNoMoveParam;
      auto bNoSize = bNoSizeParam;
      auto edisplay = edisplayParam;

      // For a software layered window, UpdateLayeredWindow is the frame commit:
      // it changes destination position, destination size and pixels atomically.
      // Applying the geometry here first creates a short interval in which the
      // HWND has the new left-resize rectangle but still contains the old frame.
      // Keep this path for visibility, activation and z-order only.
      if ((_get_ex_style() & WS_EX_LAYERED)
         && !platform_application()->use_gpu_swap_chain())
      {

         bNoMove = true;
         bNoSize = true;

      }

      bool bOk = false;

      main_send([
            this,
            hwnd,
            zorder,
            x,
            y,
            cx,
            cy,
            useractivation,
            bNoZorder,
            bNoMove,
            bNoSize,
            edisplay,
            &bOk]()
         {

            if (!is_window())
            {

               return;

            }

            information() << "windowing_win32::window::_set_window_position_unlocked";

            ::e_display edisplayOutput = e_display_none;

            ::e_display edisplayWindow = e_display_none;

            if (::IsWindowVisible(hwnd))
            {

               if (::IsIconic(hwnd))
               {

                  edisplayWindow = e_display_iconic;

               }
               else if (::IsZoomed(hwnd))
               {

                  edisplayWindow = e_display_zoomed;

               }
               else
               {

                  edisplayWindow = e_display_normal;

               }

            }

            if (edisplay == e_display_iconic)
            {

               edisplayOutput = edisplay;

            }
            else if (edisplay == e_display_notify_icon)
            {

               edisplayOutput = edisplay;

            }
            else if (edisplay == e_display_zoomed)
            {

               edisplayOutput = edisplay;

            }
            else if (windowing()->is_screen_visible(edisplay))
            {

               edisplayOutput = e_display_normal;

            }

            if (!is_equivalent_in_equivalence_sink(edisplayOutput, edisplayWindow))
            {

               //bool bToolWindow = (edisplayOutput == e_display_notify_icon);

               //if (is_different(bToolWindow, is_tool_window()))
               //{

               //   bool bShowTask = !bToolWindow;

               //   show_task(bShowTask);

               //}

               if (is_equivalent_in_equivalence_sink(edisplayOutput, e_display_normal))
               {

                  if (edisplayWindow == e_display_zoomed)
                  {

                     ::ShowWindow(hwnd, SW_RESTORE);

                  }
                  else
                  {

                     if (useractivation & ::user::e_activation_default
                         || useractivation & ::user::e_activation_set_foreground
                         || useractivation & ::user::e_activation_on_center_of_screen)
                     {

                        if (::IsZoomed(hwnd)
                            || ::IsIconic(hwnd)
                            || !::IsWindowVisible(hwnd))
                        {

                           ::ShowWindow(hwnd, SW_NORMAL);

                        }

                     }
                     else
                     {

                        if (
                           ::IsZoomed(hwnd)
                           || ::IsIconic(hwnd)
                           || !::IsWindowVisible(hwnd))
                        {

                           ::ShowWindow(hwnd, SW_SHOWNOACTIVATE);

                        }

                     }

                  }

               }
               else if (edisplayOutput == e_display_zoomed)
               {

                  ::ShowWindow(hwnd, SW_MAXIMIZE);

               }
               else if (edisplayOutput == e_display_iconic)
               {

                  ::ShowWindow(hwnd, SW_MINIMIZE);

               }
               else if (edisplayOutput == e_display_notify_icon)
               {

                  ::ShowWindow(hwnd, SW_HIDE);

                  //bToolWindow = false;

               }
               else
               {

                  ::ShowWindow(hwnd, SW_HIDE);

               }

            }

            bool bShow = windowing()->is_screen_visible(edisplayOutput) || edisplay == e_display_iconic;

            bool bHide = !windowing()->is_screen_visible(edisplayOutput) && edisplay != e_display_iconic;

            ::string strType;

            auto puserinteraction = user_interaction();

            strType = ::platform::type(puserinteraction).name();

            if (strType.contains("list_box"))
            {

               output_debug_string("list_box");

            }

            bOk = __set_window_position(
               zorder, x, y, cx, cy,
               useractivation, bNoZorder, bNoMove, bNoSize,
               bShow, bHide);


         });

      return bOk;

   }


   void window::_set_window_position_unchanged()
   {

      if (_get_ex_style() & WS_EX_LAYERED)
      {

         // If the window is layered, SetWindowPos gonna be called
         // very close to UpdateLayeredWindow call.

         ::pointer < layered_window_buffer > playeredwindowbuffer = m_pgraphicsgraphics->m_pwindowbuffer;

         playeredwindowbuffer->m_uSetWindowPosLastFlags = playeredwindowbuffer->m_uExtraFlagsSetWindowPos;

      }

   }


   bool window::client_to_screen(::i32_point *ppoint)
   {

      HWND hwnd = ::as_HWND(this->operating_system_window());

      ClientToScreen(hwnd, (POINT *)ppoint);

      return true;

   }


   bool window::screen_to_client(::i32_point *ppoint)
   {

      HWND hwnd = ::as_HWND(this->operating_system_window());

      ScreenToClient(hwnd, (POINT *)ppoint);

      return true;

   }


   //   bool window::strict_set_window_position_unlocked()
   //   {
   //
   //
   //      i32_rectangle rectangleWindowCurrent;
   //
   //      GetWindowRect(::as_HWND(this->operating_system_window()), (RECT *)&rectangleWindowCurrent);
   //
   //      //               }
   //                     //else
   //                     //{
   //
   //                     //   informationf("Update discarded");
   //
   //                     //}
   //
   //
   //                     //if (rectangleDrawing.size() == pimage->m_rectangleTag.size())
   //                     //{
   //
   //
   //
   //
   //      UINT uFlagsSetWindowPos = SWP_NOZORDER
   //         | SWP_ASYNCWINDOWPOS
   //         //| SWP_FRAMECHANGED
   //         //| SWP_NOSENDCHANGING
   //         | SWP_NOREDRAW
   //         | SWP_NOCOPYBITS
   //         //| SWP_DEFERERASE
   //         //| SWP_NOACTIVATE
   //         | SWP_SHOWWINDOW;
   //
   //      /*             if (!::IsWindowVisible(hwnd))
   //                   {
   //
   //                      warning() << "Window is not visible!!";
   //
   //                   }*/
   //
   //                   //::procedure p = [&, this]()
   //                   //   {
   //
   //      bool bSetWindowPos = false;
   //
   //      if (rectangleWindowCurrent.top_left() != point
   //|| rectangleWindowCurrent.size() != size
   //|| m_pimpl->user_interaction()->const_layout().design().has_activation_request())
   //      {
   //
   //         ::pointer < ::windowing_win32::window > pwindow;
   //
   //         pwindow = m_pimpl->m_pwindow;
   //
   //         __set_window_position(
   //            m_pimpl->user_interaction()->const_layout().design().zorder(),
   //            point.x,
   //            point.y,
   //            size.cx,
   //            size.cy,
   //            m_pimpl->user_interaction()->const_layout().design().activation(),
   //            true, false, false, true, false,
   //            uFlagsSetWindowPos);
   //
   //         bSetWindowPos = true;
   //
   //         bSizeOrPositionChanged = true;
   //
   //         m_pimpl->user_interaction()->reset_pending();
   //
   //
   //      }
   //
   //      if (bSetWindowPos)
   //      {
   //
   //         //::Sleep(4);
   //
   //      }
   //
   //      //::GdiFlush();
   //
   //      if (::IsWindowVisible(hwnd))
   //      {
   //
   //         ::UpdateLayeredWindow(hwnd, m_hdcScreen, (POINT *)&point, (SIZE *)&size, playeredwindowbuffer->m_hdc, (POINT *)&pointSrc, make_u32(0, 0, 0, 0), &blendPixelFunction, ULW_ALPHA);
   //
   //      }
   //
   //      //::GdiFlush();
   //
   //      if (bSetWindowPos)
   //      {
   //
   //         //::Sleep(8);
   //
   //      }
   //
   //   }


   //long window::get_state()
   //{

   //   windowing_output_debug_string("\n::window::get_state 1");

   //   xdisplay d(display());

   //   static const long WM_STATE_ELEMENTS = 2L;

   //   unsigned long nitems = 0;

   //   unsigned long leftover = 0;

   //   Atom atomWmState = 0;

   //   Atom actual_type = 0;

   //   ::i32 actual_format = 0;

   //   ::i32 status = 0;

   //   ::u8 * point = nullptr;

   //   if (d.m_pdata->m_atomWmState == None)
   //   {

   //      d.m_pdata->m_atomWmState = d.intern_atom("WM_STATE", false);

   //   }

   //   atomWmState = d.m_pdata->m_atomWmState;

   //   status = XGetWindowProperty(d, m_window, atomWmState, 0L, WM_STATE_ELEMENTS, False, AnyPropertyType, &actual_type,
   //      &actual_format, &nitems, &leftover, &point);

   //   if (status == 0)
   //   {

   //      long lStatus = -1;

   //      if (point != nullptr)
   //      {

   //         lStatus = (long)*i32_point;

   //      }

   //      XFree(point);

   //      windowing_output_debug_string("\n::window::get_state 1.1");

   //      return lStatus;

   //   }

   //   windowing_output_debug_string("\n::window::get_state 2");

   //   return -1;

   //}


   //bool window::is_iconic()
   //{

   //   HWND hwnd = ::as_HWND(this->operating_system_window());

   //   auto bIconic = ::IsIconic(hwnd);

   //   return bIconic != FALSE;

   //}


   bool window::is_window()
   {

      HWND hwnd = ::as_HWND(this->operating_system_window());

      auto bWindow = ::IsWindow(hwnd);

      return bWindow != FALSE;

   }


   bool window::is_window_visible()
   {

      HWND hwnd = ::as_HWND(this->operating_system_window());

      auto bWindowVisible = ::IsWindowVisible(hwnd);

      return bWindowVisible != FALSE;

   }


   bool window::is_destroying()
   {

      if (::is_null(this))
      {

         return true;

      }

      //if (m_pwindow == nullptr)
      //{

      //   return true;

      //}

      auto puserinteraction = user_interaction();

      if (!puserinteraction->m_bUserElementOk)
      {

         return true;

      }

      return false;

   }


   //bool window::on_set_window_position(const class ::zorder& zorder, ::i32 x, ::i32 y, ::i32 cx, ::i32 cy, const ::user::e_activation& useractivation, bool bNoZorder, bool bNoMove, bool bNoSize, bool bShow, bool bHide)
   //{

   //   //if (!(_get_ex_style() & WS_EX_LAYERED))
   //   {

   //      ::windowing::window::on_set_window_position(zorder, x, y, cx, cy, useractivation,
   //         bNoZorder, bNoMove, bNoSize, bShow, bHide);

   //   }

   //   return false;

   //}


#undef SET_WINDOW_POS_LOG
   //::i32_rectangle get_task_bar_rectangle() {
   //   APPBARDATA abd = { 0 };
   //   abd.cbSize = sizeof(abd);
   //   if (!::SHAppBarMessage(ABM_GETTASKBARPOS, &abd)) {
   //      throw ::exception(error_failed, "SHAppBarMessage failed.");
   //   }
   //   return abd.rc;
   //}

   class task_bar :
      virtual public ::particle
   {
   public:


      HWND m_hwnd;
      i32_rectangle m_rectangle;
      bool m_bSecondary;
      ::windowing::monitor *m_pmonitor;

   };


   class task_bar_array :
      virtual public ::pointer_array<task_bar>
   {
   public:


      task_bar_array(::windowing::display *pdisplay)
      {

         ::EnumWindows(&task_bar_array::enum_window, (LPARAM)(iptr)(void *)this);

         fill_monitor(pdisplay);

      }


      static BOOL CALLBACK enum_window(HWND hwnd, LPARAM lparam)
      {

         ::i8 sz[256];

         GetClassNameA(hwnd, sz, sizeof(sz));

         if (strcmp(sz, "Shell_TrayWnd") == 0)
         {

            auto ptaskbara = (task_bar_array *)lparam;

            ptaskbara->a_task_bar_question(hwnd, false);

         }
         else if (strcmp(sz, "Shell_SecondaryTrayWnd") == 0)
         {

            auto ptaskbara = (task_bar_array *)lparam;

            ptaskbara->a_task_bar_question(hwnd, true);

         }

         return TRUE;

      }


      void a_task_bar_question(HWND hwnd, bool bSecondary)
      {

         RECT r;

         if (GetWindowRect(hwnd, &r))
         {

            auto ptaskbar = create_newø<task_bar>();

            ptaskbar->m_hwnd = hwnd;

            ptaskbar->m_rectangle = r;

            this->add(ptaskbar);

         }

      }


      void fill_monitor(::windowing::display *pdisplay)
      {

         for (auto &ptaskbar: *this)
         {

            ptaskbar->m_pmonitor = pdisplay->get_best_monitor(ptaskbar->m_rectangle);

         }

      }


      task_bar *get_best_task_bar(const i32_rectangle &rectangle)
      {

         ::i32 iArea = 0;
         ::collection::index iFound = -1;

         for (::collection::index i = 0; i < this->get_count(); i++)
         {

            ::i32_rectangle rIntersect;

            auto ptaskbar = this->element_at(i);

            rIntersect.intersect(ptaskbar->m_pmonitor->m_rectangle, rectangle);

            if (rIntersect.area() > iArea)
            {

               iArea = rIntersect.area();

               iFound = i;

            }

         }

         if (iFound < 0)
         {

            return nullptr;

         }

         return this->element_at(iFound);

      }


   };


   bool window::__set_window_position(const class ::zorder &zorder, ::i32 x, ::i32 y, ::i32 cx, ::i32 cy,
                                      const ::user::activation &useractivation, bool bNoZorder, bool bNoMove,
                                      bool bNoSize, bool bShow, bool bHide, ::u32 nOverrideFlags)
   {

      if (m_bSizeMoveMode)
      {

         return true;

      }

      if (!is_window())
      {

         return false;

      }

      information() << "windowing_win32::window::__set_window_position";

      HWND hwnd = ::as_HWND(this->operating_system_window());

      auto pwin32windowing = win32_windowing();

      HWND hwndInsertAfter = pwin32windowing->zorder_to_hwnd(zorder);

      ::pointer < layered_window_buffer > playeredwindowbuffer = m_pgraphicsgraphics->m_pwindowbuffer;

      UINT nFlags = playeredwindowbuffer->m_uExtraFlagsSetWindowPos;

      if (zorder.is_change_request())
      {

         nFlags &= ~SWP_NOZORDER;

      }


      if (useractivation & ::user::e_activation_default)
      {

         nFlags &= ~SWP_NOACTIVATE;

      }
      else
      {

         nFlags |= SWP_NOACTIVATE;

      }

      if (bNoZorder)
      {

         nFlags |= SWP_NOZORDER;

      }

      if (bNoMove || bHide)
      {

         nFlags |= SWP_NOMOVE;

      }

      if (bNoSize || bHide)
      {

         nFlags |= SWP_NOSIZE;

      }

      if (bShow)
      {

         nFlags |= SWP_SHOWWINDOW;
         nFlags &= ~SWP_HIDEWINDOW;

      }
      else if (bHide)
      {

         nFlags |= SWP_HIDEWINDOW;
         nFlags &= ~SWP_SHOWWINDOW;

      }


      //if (::GetWindowLong(hwnd, GWL_EXSTYLE) & WS_EX_LAYERED)
      //{

      //   nFlags |= SWP_NOMOVE;

      //   nFlags |= SWP_NOSIZE;

      //}

      if (_get_ex_style() & WS_EX_LAYERED)
      {

         // If the window is layered, SetWindowPos gonna be called
         // very close to UpdateLayeredWindow call.

         ::pointer < layered_window_buffer > playeredwindowbuffer = m_pgraphicsgraphics->m_pwindowbuffer;

         playeredwindowbuffer->m_uSetWindowPosLastFlags = nFlags;

         playeredwindowbuffer->m_hwndSetWindowPosLastInsertAfter = hwndInsertAfter;

         playeredwindowbuffer->m_activationSetWindowPosLast = useractivation;

         return true;

      }

      information() << "::SetWindowPos " << ::i32_rectangle_dimension(x, y, cx, cy);

      if (!(nFlags & SWP_NOMOVE))
      {

         m_pointWindow.x = x;

         m_pointWindow.y = y;

      }

      if (!(nFlags & SWP_NOSIZE))
      {

         m_sizeWindow.cx = cx;

         m_sizeWindow.cy = cy;

      }

      if (useractivation & ::user::e_activation_set_popup
          || useractivation & ::user::e_activation_for_context_menu)
      {

         _modify_style(0, WS_POPUP);

         nFlags |= SWP_FRAMECHANGED;

         nFlags &= ~SWP_NOACTIVATE;

         nFlags &= ~SWP_NOREDRAW;

         nFlags &= ~SWP_NOCOPYBITS;

         nFlags &= ~SWP_ASYNCWINDOWPOS;

      }

      //if (useractivation.eflag() & ::user::e_activation_for_context_menu)
      //{

      //   ::i32 bottom = y + cy;

      //   auto rectangle = ::i32_rectangle_dimension(x, y, cx, cy);

      //   task_bar_array taskbara(windowing()->display());

      //   auto ptaskbar = taskbara.get_best_task_bar(rectangle);

      //   ::i32 iBottomTaskBar = ptaskbar->m_rectangle.bottom;

      //   ::i32 iBottomMonitor = ptaskbar->m_pmonitor->m_rectangle.bottom;

      //   if (iBottomTaskBar == iBottomMonitor)
      //   {

      //      if (bottom > ptaskbar->m_rectangle.top)
      //      {

      //         bottom = ptaskbar->m_rectangle.top - 16;

      //         y = bottom - cy;

      //      }

      //   }

      //}

      auto bSetWindowPos = ::SetWindowPos(
         hwnd, hwndInsertAfter,
         x, y, cx, cy, nFlags);

      if (useractivation & ::user::e_activation_set_foreground)
      {

         information() << "__set_window_position SetForegroundWindow BringWindowToTop SetActiveWindow";

         ::SetForegroundWindow(hwnd);

         ::BringWindowToTop(hwnd);

         ::SetActiveWindow(hwnd);

      }

      return bSetWindowPos != FALSE;

   }


   ////bool window::_set_window_position(const class ::zorder& zorder, ::i32 x, ::i32 y, ::i32 cx, ::i32 cy, const ::user::e_activation& useractivation, bool bNoZorder, bool bNoMove, bool bNoSize, bool bShow, bool bHide, ::u32 nOverrideFlags)
   //bool window::_configure_window_unlocked(const class ::zorder & zorder, const ::user::e_activation & useractivation, bool bNoZorder, ::e_display edisplay)
   //{

   //   //::i32_rectangle rectangle;

   //   //rectangle.left = x;
   //   //rectangle.top = y;
   //   //rectangle.set_width(cx);
   //   //rectangle.set_height(cy);

   //   //placement_log()->add(rectangle);

   //   //if (nOverrideFlags == 0)
   //   //{

   //   //   if (bNoMove)
   //   //   {

   //   //      nOverrideFlags |= SWP_NOMOVE;

   //   //   }

   //   //   if (bNoSize)
   //   //   {

   //   //      nOverrideFlags |= SWP_NOSIZE;

   //   //   }

   //   //   if (bNoZorder)
   //   //   {

   //   //      nOverrideFlags |= SWP_NOZORDER;

   //   //   }

   //   //   if (bShow)
   //   //   {

   //   //      nOverrideFlags |= SWP_SHOWWINDOW;

   //   //   }

   //   //   if (bHide)
   //   //   {

   //   //      nOverrideFlags |= SWP_HIDEWINDOW;

   //   //   }

   //   //}

   //   //if (useractivation.eflag() & ::user::e_activation_no_activate)
   //   //{

   //   //   nOverrideFlags |= SWP_NOACTIVATE;

   //   //}

   //   //if (useractivation.eflag() & ::user::e_activation_set_popup)
   //   //{

   //   //   _modify_style(0, WS_POPUP);

   //   //}


   //   HWND hwnd = ::as_HWND(this->operating_system_window());

   //   ::pointer < class windowing > pwindowing = this->windowing();

   //   HWND hwndZorder = pwindowing->zorder_to_hwnd(zorder);

   //   //if (hwndZorder != nullptr)
   //   //{

   //   //   nOverrideFlags &= ~SWP_NOZORDER;

   //   //}

   //   /*bool bIsWindowVisible = ::IsWindowVisible(hwnd);

   //   if (!(GetWindowLong(hwnd, GWL_EXSTYLE) & WS_EX_LAYERED)
   //      || (bIsWindowVisible && bHide)
   //      || !(bIsWindowVisible && bShow))
   //   {

   //      ::SetWindowPos(hwnd, hwndZorder, x, y, cx, cy, nOverrideFlags);

   //   }*/

   //   if (useractivation & ::user::e_activation_set_foreground)
   //   {

   //      ::SetForegroundWindow(hwnd);

   //      ::BringWindowToTop(hwnd);

   //   }

   //   //user_interaction()->set_position({x, y}, ::user::e_layout_window);
   //   //user_interaction()->set_size({ cx, cy }, ::user::e_layout_window);

   //   return true;

   //}

   //
   //      synchronous_lock synchronouslock(x11_mutex());
   //
   //      windowing_output_debug_string("\n::window::set_window_position 1");
   //
   //      auto pdisplay = display();
   //
   //      xdisplay d(pdisplay);
   //
   //      XWindowAttributes attrs = {};
   //
   //      Window w = window();
   //
   //      if (!XGetWindowAttributes(pdisplay, w, &attrs))
   //      {
   //
   //         windowing_output_debug_string("\n::window::set_window_position 1.1 xgetwindowattr failed");
   //
   //         return false;
   //
   //      }
   //
   //      if (nFlags & SWP_SHOWWINDOW)
   //      {
   //
   //         if (attrs.map_state == IsUnmapped)
   //         {
   //
   //            windowing_output_debug_string("\n::window::set_window_position Mapping Window 1.2");
   //
   //            XMapWindow(display(), window());
   //
   //         }
   //
   //         if (!XGetWindowAttributes(display(), window(), &attrs))
   //         {
   //
   //            windowing_output_debug_string("\n::window::set_window_position 1.3 xgetwindowattr failed");
   //
   //            return false;
   //
   //         }
   //
   //      }
   //
   //      bool bMove = !(nFlags & SWP_NOMOVE);
   //
   //      bool bSize = !(nFlags & SWP_NOSIZE);
   //
   //      if (bMove)
   //      {
   //
   //         if (bSize)
   //         {
   //
   //            windowing_output_debug_string("\n::window::set_window_position Move Resize Window 1.4");
   //
   //#ifdef SET_WINDOW_POS_LOG
   //
   //            information() << "XMoveResizeWindow (%d, %d) - (%d, %d)", x, y, cx, cy;
   //
   //#endif
   //
   //            if (cx <= 0 || cy <= 0)
   //            {
   //
   //               cx = 1;
   //
   //               cy = 1;
   //
   //#ifdef SET_WINDOW_POS_LOG
   //
   //               information() << "Changing parameters... (%d, %d) - (%d, %d)", x, y, cx, cy;
   //
   //#endif
   //
   //            }
   //
   //            XMoveResizeWindow(display(), window(), x, y, cx, cy);
   //
   //         }
   //         else
   //         {
   //
   //            windowing_output_debug_string("\n::window::set_window_position Move Window 1.4.1");
   //
   //            XMoveWindow(display(), window(), x, y);
   //
   //         }
   //
   //      }
   //      else if (bSize)
   //      {
   //
   //         windowing_output_debug_string("\n::window::set_window_position Resize Window 1.4.2");
   //
   //         XResizeWindow(display(), window(), cx, cy);
   //
   //      }
   //
   //      //   if(bMove || bSize)
   //      //   {
   //      //
   //      //      if(attrs.override_redirect)
   //      //      {
   //      //
   //      //         if(!(puserinteraction->m_ewindowflag & e_window_flag_arbitrary_positioning))
   //      //         {
   //      //
   //      //            XSetWindowAttributes set;
   //      //
   //      //            set.override_redirect = False;
   //      //
   //      //            if(!XChangeWindowAttributes(display(), window(), CWOverrideRedirect, &set))
   //      //            {
   //      //
   //      //               information() << "linux::window::_native_create_window_ex failed to clear override_redirect";
   //      //
   //      //            }
   //      //
   //      //         }
   //      //
   //      //      }
   //      //
   //      //   }
   //
   //
   //      if (nFlags & SWP_HIDEWINDOW)
   //      {
   //
   //         if (attrs.map_state == IsImpactable)
   //         {
   //
   //            windowing_output_debug_string("\n::window::set_window_position Withdraw Window 1.4.3");
   //
   //            XWithdrawWindow(display(), window(), m_iScreen);
   //
   //         }
   //
   //      }
   //
   //      if (!XGetWindowAttributes(display(), window(), &attrs))
   //      {
   //
   //         windowing_output_debug_string("\n::window::set_window_position xgetwndattr 1.4.4");
   //
   //         return false;
   //
   //      }
   //
   //      if (attrs.map_state == IsImpactable || (nFlags & SWP_SHOWWINDOW))
   //      {
   //
   //         if (!(nFlags & SWP_NOZORDER))
   //         {
   //
   //            if (zorder.m_ezorder == e_zorder_top_most)
   //            {
   //
   //               if (m_iaNetWmState[net_wm_state_above] != 1)
   //               {
   //
   //                  wm_state_above_raw(this, true);
   //
   //               }
   //
   //               XRaiseWindow(display(), window());
   //
   //            }
   //            else if (zorder.m_ezorder == e_zorder_top)
   //            {
   //
   //               if (m_iaNetWmState[net_wm_state_above] != 0
   //                  || m_iaNetWmState[net_wm_state_below] != 0
   //                  || m_iaNetWmState[net_wm_state_hidden] != 0
   //                  || m_iaNetWmState[net_wm_state_maximized_horz] != 0
   //                  || m_iaNetWmState[net_wm_state_maximized_vert] != 0
   //                  || m_iaNetWmState[net_wm_state_fullscreen] != 0)
   //               {
   //
   //                  wm_state_clear_raw(this, false);
   //
   //               }
   //
   //               XRaiseWindow(display(), window());
   //
   //            }
   //            else if (zorder.m_ezorder == e_zorder_bottom)
   //            {
   //
   //               if (m_iaNetWmState[net_wm_state_below] != 1)
   //               {
   //
   //                  wm_state_below_raw(this, true);
   //
   //               }
   //
   //               XLowerWindow(display(), window());
   //
   //            }
   //
   //         }
   //
   //         puserinteraction->ModifyStyle(0, WS_VISIBLE, 0);
   //
   //      }
   //      else
   //      {
   //
   //         puserinteraction->ModifyStyle(WS_VISIBLE, 0, 0);
   //
   //      }
   //
   //      //on_change_visibility();
   //
   //      windowing_output_debug_string("\n::window::set_window_position 2");
   //
   //      return 1;
   //
   //   }


   void window::set_mouse_cursor(::windowing::cursor *pcursor)
   {

      if (m_bSizeMoveMode)
      {

         return;

      }

      ::windowing::window::set_mouse_cursor(pcursor);

      windowing()->set_mouse_cursor2(pcursor);

      //HCURSOR hcursor = nullptr;
      //
      //if (::is_set(pcursor))
      //{

      //   hcursor = (HCURSOR)pcursor->get_os_data();

      //   if (hcursor == nullptr)
      //   {

      //      //auto estatus =
      //
      //      pcursor->_create_os_cursor();

      //      //if (!estatus)
      //      //{

      //      //   return estatus;

      //      //};

      //      hcursor = (HCURSOR)pcursor->get_os_data();

      //      //if (!hcursor)
      //      //{

      //      //   return error_resource;

      //      //}

      //   }

      //}

      //// At windows SetMouseCursor(nullptr) removes the cursor from screen
      //// similar apis in other platforms behave the same?

      //if (!::SetCursor(hcursor))
      //{

      //   throw ::exception(error_failed);

      //}

      ////return ::success;

   }


   //::i32_point window::get_mouse_cursor_host_position()
   //{

   //   POINT point;

   //   ::GetCursorPos(&point);

   //   ::ScreenToClient(::as_HWND(this->operating_system_window()), &point);

   //   ::i32_point i32_point;

   //   i32_point.x = point.x;

   //   i32_point.y = point.y;

   //   return i32_point;

   //}
   //

   //::i32_point window::get_mouse_cursor_absolute_position()
   //{

   //   POINT point;

   //   ::GetCursorPos(&point);

   //   ::i32_point i32_point;

   //   i32_point.x = point.x;

   //   i32_point.y = point.y;

   //   return i32_point;

   //}


   //bool window::reset(::windowing::cursor * pcursor, ::aura::session * psession)
   //{

   //   synchronous_lock synchronouslock(psession->synchronization());

   //   if (::is_null(puserinteraction))
   //   {

   //      return false;

   //   }

   //   App(puserinteraction).window_set_mouse_cursor(puserinteraction->_HWND(), 0);

   //   return true;

   //}


   //void window::message_handler(::message::message * pmessage)
   //{
   //
   //   if (pmessage->m_eusermessage == (enum_message)WM_SYSCOMMAND)
   //   {

   //      if (pmessage->m_wparam == SC_SCREENSAVE)
   //      {

   //         auto puserinteraction = user_interaction();

   //         if (puserinteraction && !puserinteraction->_001CanEnterScreenSaver())
   //         {

   //            pmessage->m_bRet = true;

   //            pmessage->m_lresult = 0;

   //         }

   //         return;

   //      }
   //      else if (pmessage->m_wparam == SC_MAXIMIZE)
   //      {

   //         auto puserinteraction = user_interaction();

   //         if (puserinteraction && !puserinteraction->_001Maximize())
   //         {

   //            pmessage->m_bRet = true;

   //            pmessage->m_lresult = 0;

   //         }

   //         return;
   //      }
   //      else if (pmessage->m_wparam == SC_RESTORE)
   //      {

   //         auto puserinteraction = user_interaction();

   //         if (puserinteraction && !puserinteraction->_001Restore())
   //         {

   //            pmessage->m_bRet = true;

   //            pmessage->m_lresult = 0;

   //         }

   //         return;
   //      }

   //   }

   //   auto puserinteraction = user_interaction();

   //   if (puserinteraction)
   //   {

   //      puserinteraction->message_handler(pmessage);

   //   }

   //}


   //   int_bool window::set_mouse_cursor(hwnd window, hcursor hcursor)
   //   {
   //
   //#ifdef WINDOWS_DESKTOP
   //
   //      __UNREFERENCED_PARAMETER(window);
   //
   //      if (!::SetCursor(hcursor))
   //      {
   //
   //         return false;
   //
   //      }
   //
   //#endif
   //
   //      return true;
   //
   //   }


   bool window::get_window_placement(WINDOWPLACEMENT *puserinteractionpl)
   {

      puserinteractionpl->length = sizeof(WINDOWPLACEMENT);

      return ::GetWindowPlacement(::as_HWND(this->operating_system_window()), puserinteractionpl) != false;

   }


   bool window::set_window_placement(const WINDOWPLACEMENT *puserinteractionpl)
   {

      auto puserinteraction = user_interaction();

      synchronous_lock synchronouslock(puserinteraction->synchronization());

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

      ((WINDOWPLACEMENT *)puserinteractionpl)->length = sizeof(WINDOWPLACEMENT);

      return ::SetWindowPlacement(::as_HWND(this->operating_system_window()), puserinteractionpl) != false;

   }


   void window::set_foreground_window(::user::activation_token *puseractivationtoken)
   {

      return _set_foreground_window_unlocked(puseractivationtoken);

   }


   void window::_set_foreground_window_unlocked(::user::activation_token *puseractivationtoken)
   {

      bool bPosted = false;

      if (puseractivationtoken)
      {

         ::cast<::win32::acme::windowing::activation_token> pactivationtoken = puseractivationtoken;

         if (pactivationtoken)
         {

            pactivationtoken->m_ptaskForeground->post([this]()
            {

               HWND hwnd = ::as_HWND(this->operating_system_window());

               ::SetForegroundWindow(hwnd);

            });

            bPosted = true;

         }

      }

      if (!bPosted)
      {

         HWND hwnd = ::as_HWND(this->operating_system_window());

         ::SetForegroundWindow(hwnd);

      }

      //// special activate logic for floating toolbars and palettes
      //auto pActiveWnd = GetForegroundWindow();

      //if (!pActiveWnd || !((pActiveWnd)->_HWND() == _HWND() || ::IsChild((pActiveWnd)->_HWND(), _HWND())))
      //{
      //   // clicking on floating frame when it does not have
      //   // focus itself -- activate the toplevel frame instead.

      //   auto puserinteractionTopLevel = get_top_level();

      //   if (puserinteractionTopLevel)
      //   {

      //      puserinteractionTopLevel->set_foreground_window();

      //   }

   }


   void window::_001OnSysCommand(::message::message *pmessage)
   {

      auto wparam = pmessage->m_wparam;

      if (wparam == SC_SCREENSAVE)
      {

         auto puserinteraction = user_interaction();

         if (puserinteraction && !puserinteraction->_001CanEnterScreenSaver())
         {

            pmessage->m_bRet = true;

            pmessage->m_lresult = 0;

         }

         return;

      }
      else if (wparam == SC_MAXIMIZE)
      {

         auto puserinteraction = user_interaction();

         if (puserinteraction)
         {
            puserinteraction->_001Maximize();

            pmessage->m_bRet = true;

            pmessage->m_lresult = 0;

         }

         return;

      }
      else if (wparam == SC_CLOSE)
      {

         post_message(::user::e_message_close);

      }
      else if (wparam == SC_RESTORE)
      {

         auto puserinteraction = user_interaction();

         if (puserinteraction)
         {

            puserinteraction->on_display_restore(pmessage->user_activation_token());

         }

         pmessage->m_bRet = true;

         pmessage->m_lresult = 0;

         return;

      }
      else if (wparam == SC_TASKLIST)
      {

         auto puserinteraction = user_interaction();

         if (puserinteraction)
         {

            puserinteraction->on_display_task_list(pmessage->user_activation_token());

         }

         pmessage->m_bRet = true;

         pmessage->m_lresult = 0;

         return;

      }
      else if (wparam == SC_MINIMIZE)
      {

         auto puserinteraction = user_interaction();

         if (puserinteraction)
         {

            //if (puserinteraction->layout().m_statea[::user::e_layout_normal].m_bAutoRefresh)
            {

               // puserinteraction->clear_prodevian();

            }

            //if (puserinteraction->layout().m_statea[::user::e_layout_normal].display() == e_display_zoomed)
            //{

            //   puserinteraction->_001Maximize();

            //}
            //else
            //{

            puserinteraction->on_system_command(e_system_command_minimize);

            //            }

            pmessage->m_bRet = true;

            pmessage->m_lresult = 0;

         }

         return;

      }
      else if (wparam == SC_MOVE)
      {

         auto puserinteraction = user_interaction();

         if (puserinteraction)
         {

            puserinteraction->m_ekeyboardmode = ::user::e_keyboard_mode_reposition;

            puserinteraction->set_keyboard_focus();

         }

      }
      else if (wparam == SC_SIZE)
      {

         auto puserinteraction = user_interaction();

         if (puserinteraction)
         {

            puserinteraction->m_ekeyboardmode = ::user::e_keyboard_mode_resize;

            puserinteraction->set_keyboard_focus();

         }

      }
      else if (wparam == 123)
      {

         application()->show_about_box(pmessage->user_activation_token());

      }

   }


   void window::_001OnPaint(::message::message *pmessage)
   {

      //HideCaret();

      //PAINTSTRUCT ps;
      //HDC hdc1 = BeginPaint(m_pacmewindowingwindow, &ps);
      //// TODO: Add any drawing code that uses hdc here...
      //EndPaint(m_pacmewindowingwindow, &ps);

      //return
      //   ;
      //if (GetExStyle() & WS_EX_LAYERED)
      //{


      //   return;

      //}

      ::i32_rectangle rectangleWindow;

      auto puserinteraction = user_interaction();

      rectangleWindow = puserinteraction->screen_rectangle();

      PAINTSTRUCT paint;

      memory_set(&paint, 0, sizeof(paint));

      HDC hdc = ::BeginPaint(::as_HWND(this->operating_system_window()), &paint);

      ::SelectClipRgn(hdc, nullptr);

      ::i32_rectangle rectanglePaint;

      ::i32_rectangle rectangleUpdate;

      rectanglePaint = paint.rcPaint;


      throw ::exception(todo);

      //if (rectanglePaint.is_null() || (GetExStyle() & WS_EX_LAYERED))
      //{

      //   rectangleUpdate = rectangleWindow;

      //   rectanglePaint = rectangleWindow;

      //   puserinteraction->_001ScreenToClient(rectanglePaint, ::user::e_layout_design);

      //}
      //else
      //{

      //   rectangleUpdate = rectanglePaint;

      //}

      //if (m_pgraphics.is_null())
      //{

      //   update_graphics_resources();

      //}

      //::pointer<::windows::buffer>pbuffer = m_pgraphics;

      //ASSERT(pbuffer.is_set());

      //single_lock synchronouslock(pbuffer->mutex());

      //auto & buffer = pbuffer->m_osbuffera[!pbuffer->m_iCurrentBuffer];

      //::BitBlt(hdc, rectangleUpdate.left, rectangleUpdate.top, rectangleUpdate.width(), rectangleUpdate.height(), buffer.m_hdc, 0, 0, SRCCOPY);


      //if (m_spgraphics.is_set())
      //{

      //   ::draw2d::graphics_pointer & pdraw2dgraphics = m_spgraphics->on_begin_draw();

      //   if (pdraw2dgraphics != nullptr)
      //   {

      //      try
      //      {

      //         _001Print(pdraw2dgraphics);

      //      }
      //      catch (...)
      //      {


      //      }

      //      ::draw2d::graphics_pointer g(e_create);

      //      try
      //      {

      //         if (pdraw2dgraphics != nullptr && g->attach_hdc(hdc))
      //         {

      //            pdraw2dgraphics->SetViewportOrg(0, 0);

      //            g->BitBlt(rectanglePaint.left, rectanglePaint.top, rectanglePaint.width(), rectanglePaint.height(), pdraw2dgraphics, rectangleUpdate.left, rectangleUpdate.top);

      //         }

      //      }
      //      catch (...)
      //      {

      //      }

      //   }

      //}

      ::EndPaint(::as_HWND(this->operating_system_window()), &paint);

      pmessage->m_bRet = true;

      pmessage->m_lresult = 0;

      //ShowCaret();

   }


   //::user::interaction * window::set_parent(::user::interaction * pWndNewParent)
   //{

   //   return nullptr;

   //   //ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   //return psystem->ui_from_handle(::SetParent(::as_HWND(this->operating_system_window()), pWndNewParent->_HWND()));

   //}


   //::user::interaction * window::get_parent() const
   //{

   //   return nullptr;

   //   //if (!::IsWindow(::as_HWND(this->operating_system_window())))
   //   //{

   //   //   return nullptr;

   //   //}

   //   //if (::as_HWND(this->operating_system_window()); == nullptr)
   //   //{

   //   //   return nullptr;

   //   //}

   //   //HWND hwndParent = ::GetParent(::as_HWND(this->operating_system_window()));

   //   //if (hwndParent == nullptr)
   //   //{

   //   //   return nullptr;

   //   //}

   //   //return psystem->ui_from_handle(hwndParent);

   //}


   bool window::is_iconic()
   {

      //if (_get_ex_style() & WS_EX_LAYERED)
      //{
      //
      //   auto puserinteraction = user_interaction();

      //   return puserinteraction->const_layout().sketch().display() == ::e_display_iconic;

      //}
      //else
      {

         if (!::IsWindow(::as_HWND(this->operating_system_window())))
         {

            return false;

         }

         return ::IsIconic(::as_HWND(this->operating_system_window())) != false;

      }

   }


   ::windowing::window *window::window_get_owner()
   {

      auto operatingsystemwindow = get_owner_operating_system_window();

      auto pacmewindowingwindow = win32_windowing()->acme_windowing_window(operatingsystemwindow);

      ::cast<::windowing::window> pwindowingwindow = pacmewindowingwindow;

      return pwindowingwindow;

   }


   ::operating_system::window window::get_owner_operating_system_window()
   {

      auto hwnd = ::as_HWND(this->operating_system_window());

      if (!::IsWindow(hwnd))
      {

         return nullptr;

      }

      if (::as_HWND(this->operating_system_window()) == nullptr)
      {

         return nullptr;

      }

      HWND hwndOwner = ::GetWindow(::as_HWND(this->operating_system_window()), GW_OWNER);

      if (hwndOwner == nullptr)
      {

         return window_get_parent()->operating_system_window();

      }

      auto operatingsystemwindow = as_operating_system_window(hwndOwner);

      //auto pacmewindowingwindow = system()->acme_windowing()->acme_windowing_window(operatingsystemwindow);

      //return as_oswindow(hwndOwner);

      return operatingsystemwindow;

   }


   void window::set_owner(::windowing::window *pWndNewOwner)
   {

      auto hwnd = ::as_HWND(this->operating_system_window());

      HWND hwndOwner = nullptr;

      if (::is_set(pWndNewOwner))
      {

         hwndOwner = ::as_HWND(pWndNewOwner->operating_system_window());

      }

      if (!::SetWindowLongPtr(hwnd, GWLP_HWNDPARENT, (LONG_PTR)hwndOwner))
      {

         //return ::error_failed;

         throw ::exception(error_failed);

      }

      //return ::success;

   }


   //::i32 window::get_window_long(::i32 nIndex) const
   //{
   //   return ::GetWindowLong(::as_HWND(this->operating_system_window()), nIndex);
   //}

   //::i32 window::set_window_long(::i32 nIndex, ::i32 lValue)
   //{
   //   return ::SetWindowLong(::as_HWND(this->operating_system_window()), nIndex, lValue);
   //}


   //iptr window::get_window_long_ptr(::i32 nIndex) const
   //{

   //   return ::GetWindowLongPtr(::as_HWND(this->operating_system_window()), nIndex);

   //}


   //iptr window::set_window_long_ptr(::i32 nIndex, iptr lValue)
   //{

   //   return ::SetWindowLongPtr(::as_HWND(this->operating_system_window()), nIndex, lValue);

   //}


   // window
   /* window::operator hwnd() const
   { return this == nullptr ? nullptr : ::as_HWND(this->operating_system_window());; }*/
   //bool window::operator==(const window & wnd) const
   //{

   //   return (((window *)&wnd)->_HWND()) == ((window *)this)->_HWND();

   //}


   //bool window::operator!=(const window & wnd) const
   //{

   //   return (((window *)&wnd)->_HWND()) != ((window *)this)->_HWND();

   //}


   //::u32 window::GetStyle() const
   //{

   //   if (!::IsWindow(::as_HWND(this->operating_system_window())))
   //      return 0;

   //   return (::u32)::GetWindowLong(::as_HWND(this->operating_system_window()), GWL_STYLE);

   //}


   void window::default_message_handler(::message::message *pmessage)
   {

      HWND hwnd = ::as_HWND(pmessage->m_operatingsystemwindow);

      UINT message = pmessage->m_eusermessage;

      WPARAM wparam = pmessage->m_wparam;

      LPARAM lparam = pmessage->m_lparam;

      LRESULT lresult = ::DefWindowProcW(hwnd, message, wparam, lparam);

      pmessage->m_lresult = lresult;

   }





   //bool window::ModifyStyleEx(::u32 dwRemove, ::u32 dwAdd, ::u32 nFlags)
   //{

   //   if (!::IsWindow(::as_HWND(this->operating_system_window())))
   //      return false;

   //   return ModifyStyleEx(::as_HWND(this->operating_system_window()), dwRemove, dwAdd, nFlags);

   //}


   lresult window::send_message(::user::enum_message eusermessage, ::wparam wparam, ::lparam lparam)
   {

      return ::SendMessage(::as_HWND(this->operating_system_window()), eusermessage, wparam, lparam);

   }


   void window::post_message(::user::enum_message eusermessage, ::wparam wparam, ::lparam lparam)
   {

      HWND hwnd = ::as_HWND(this->operating_system_window());

      BOOL bOk = ::PostMessage(hwnd, eusermessage, wparam, lparam);

      if (!bOk)
      {

         throw ::exception(error_failed);

      }

   }


   //bool window::DragDetect(const ::i32_point & point) const
   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   return ::DragDetect(((window *)this)->_HWND(), i32_point) != false;

   //}


   void window::set_window_text(const ::scoped_string &scopedstr)
   {

      DWORD_PTR lresult = 0;

      auto puserinteraction = user_interaction();

      puserinteraction->m_strWindowText2 = scopedstr;

      wstring wstrText(puserinteraction->m_strWindowText2);

      const unichar *pwszText = wstrText;

      if (!::SendMessageTimeoutW(::as_HWND(this->operating_system_window()), WM_SETTEXT, 0, (LONG_PTR)pwszText, SMTO_ABORTIFHUNG, 500, &lresult))
      {

         return;

      }

      //string str;

      //get_window_text(str);

   }


   //::string window::get_window_text()
   //{

   //   string str;

   //   get_window_text(str);

   //   ansi_count_copy(pszString, str, (size_t)minimum(nMaxCount, str.length()));

   //   return str.length();

   //}


   ::string window::get_window_text()
   {

      DWORD_PTR lresult = 0;

      if (!::SendMessageTimeoutW(::as_HWND(this->operating_system_window()), WM_GETTEXTLENGTH, 0, 0, SMTO_ABORTIFHUNG, 90, &lresult))
      {

         return {};

      }

      wstring wstr;

      auto p = wstr.get_buffer(lresult);

      if (!::SendMessageTimeoutW(::as_HWND(this->operating_system_window()), WM_GETTEXT, (lparam)p, lresult + 1, SMTO_ABORTIFHUNG, 90, &lresult))
      {

         return {};

      }

      wstr.release_buffer();

      return wstr;

   }


   //character_count window::get_window_text_length()
   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   return ::GetWindowTextLength(::as_HWND(this->operating_system_window()));

   //}


   //void window::DragAcceptFiles(bool bAccept)
   //{
   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
   //   ::DragAcceptFiles(::as_HWND(this->operating_system_window()), bAccept);
   //}


   ::u32 window::ArrangeIconicWindows()
   {

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
      return ::ArrangeIconicWindows(::as_HWND(this->operating_system_window()));

   }


   //::i32 window::SetWindowRgn(HRGN hRgn,bool bRedraw)
   //{

   //   //ASSERT(::IsWindow(::as_HWND(this->operating_system_window()))); return ::SetWindowRgn(::as_HWND(this->operating_system_window()),hRgn,bRedraw);

   //}


   //::i32 window::GetWindowRgn(HRGN hRgn)
   //{

   //   //ASSERT(::IsWindow(::as_HWND(this->operating_system_window())) && hRgn != nullptr); return ::GetWindowRgn(::as_HWND(this->operating_system_window()),hRgn);

   //}


   //void window::bring_to_top(::e_display edisplay)
   //{

   //   if (get_parent() == nullptr)
   //   {

   //      // place the window on top except for certain nCmdShow

   //      if (is_visible(edisplay)
   //         && edisplay_command(edisplay) != e_display_iconic &&
   //         !no_activate(edisplay))
   //      {

   //         HWND hwnd = ::as_HWND(this->operating_system_window());

   //         hwnd = ::GetLastActivePopup(hwnd);

   //         ::user::interaction * puserinteraction = psystem->ui_from_handle(hwnd);

   //         if (puserinteraction == nullptr)
   //            BringWindowToTop();
   //         else
   //            puserinteraction->BringWindowToTop();

   //      }

   //   }

   //}

   // MSDN
   // Brings the specified window to the top of the Z order.
   // If the window is a top-level window, it is activated.
   // If the window is a child window, the top-level parent
   // window associated with the child window is activated.
   //
   // Use the BringWindowToTop function to uncover any window
   // that is partially or completely obscured by other windows.
   // Calling this function is similar to calling the set_window_position
   // function to change a window's position in the Z order.
   // BringWindowToTop does not make a window a top-level window.

   //bool window::BringWindowToTop()
   //{

   //   bool bOk = ::BringWindowToTop(::as_HWND(this->operating_system_window())) != false;


   //   if (GetExStyle() & WS_EX_LAYERED)
   //   {

   //      if (!(GetExStyle() & WS_EX_TOPMOST))
   //      {

   //         ::set_window_position(::as_HWND(this->operating_system_window()), (HWND)e_zorder_top, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);

   //         //::set_window_position(::as_HWND(this->operating_system_window()),(HWND)e_zorder_top,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);

   //         //::set_window_position(::as_HWND(this->operating_system_window()),(HWND)e_zorder_top_most,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);

   //         //::set_window_position(::as_HWND(this->operating_system_window()),(HWND)e_zorder_top,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);

   //      }

   //   }

   //   return bOk;

   //}


   //void window::MapWindowPoints(::user::window * puserinteractionTo, ::i32_point * pPoint, ::u32 nCount)
   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   ::MapWindowPoints(::as_HWND(this->operating_system_window()), puserinteractionTo->_HWND(), pPoint, nCount);

   //}


   //void window::MapWindowPoints(::user::window * puserinteractionTo, ::i32_rectangle * prectangle)

   //{
   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
   //   ::MapWindowPoints(::as_HWND(this->operating_system_window()), puserinteractionTo->_HWND(), (::i32_point *)prectangle, 2);

   //}


   void window::UpdateWindow()
   {
      ::UpdateWindow(::as_HWND(this->operating_system_window()));
   }


   void window::SetRedraw(bool bRedraw)
   {
      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
      ::SendMessage(::as_HWND(this->operating_system_window()), WM_SETREDRAW, bRedraw, 0);
   }


   bool window::GetUpdateRect(::i32_rectangle *prectangle, bool bErase)
   {

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
      RECT r;
      auto bOk = ::GetUpdateRect(::as_HWND(this->operating_system_window()), &r, bErase) != false;

      *prectangle = r;

      return bOk;

   }


   ::i32 window::GetUpdateRgn(::draw2d::region *pRgn, bool bErase)
   {

      //ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
      //return ::GetUpdateRgn(::as_HWND(this->operating_system_window()), (HRGN)pRgn->get_os_data(), bErase);

      return 0;

   }


   void window::Invalidate(bool bErase)
   {
      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
      ::InvalidateRect(::as_HWND(this->operating_system_window()), nullptr, bErase);
   }


   void window::InvalidateRect(const ::i32_rectangle *rectangle, bool bErase)

   {
      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
      ::InvalidateRect(::as_HWND(this->operating_system_window()), (RECT *)rectangle, bErase);

   }


   void window::InvalidateRgn(::draw2d::region *pRgn, bool bErase)
   {

      //ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
      //::InvalidateRgn(::as_HWND(this->operating_system_window()), (HRGN)pRgn->get_os_data(), bErase);

   }


   void window::ValidateRect(const ::i32_rectangle *rectangle)

   {

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

      ::ValidateRect(::as_HWND(this->operating_system_window()), (RECT *)rectangle);


   }


   void window::ValidateRgn(::draw2d::region *pRgn)
   {

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

      //::ValidateRgn(::as_HWND(this->operating_system_window()), (HRGN)pRgn->get_os_data());

   }


   void window::_on_configure_notify_unlocked(const ::i32_rectangle &rectangle)
   {

      if (has_finishing_flag() || has_destroying_flag())
      {

         return;

      }

      //auto p = rectangle.origin();

      //::pointer < buffer > pbuffer = m_pgraphicsgraphics;

      //if (!pbuffer)
      //{

      //   return;

      //}

      //{

      //   auto pitem = pbuffer->get_buffer_item();

      //   if (pitem)
      //   {

      //      pitem->m_pointBufferItemWindow = p;

      //   }

      //}

      //{

      //   auto pitem = pbuffer->get_screen_item();

      //   if (pitem)
      //   {

      //      pitem->m_pointBufferItemWindow = p;

      //   }

      //}

      ::windowing::window::_on_configure_notify_unlocked(rectangle);

   }


   void window::ShowOwnedPopups(bool bShow)
   {

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

      ::ShowOwnedPopups(::as_HWND(this->operating_system_window()), bShow);

   }


   ::draw2d::graphics_pointer  window::GetDCEx(::draw2d::region *prgnClip, ::u32 flags)
   {

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

      auto pdraw2dgraphics = createø<::draw2d::graphics>();

      throw ::exception(todo);

      //pdraw2dgraphics->attach(::GetDCEx(::as_HWND(this->operating_system_window()), (HRGN)prgnClip->get_os_data(), flags));

      return pdraw2dgraphics;


   }


   bool window::LockWindowUpdate()
   {

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

      return ::LockWindowUpdate(::as_HWND(this->operating_system_window())) != false;

   }


   void window::UnlockWindowUpdate()
   {

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

      ::LockWindowUpdate(nullptr);

   }


   bool window::RedrawWindow(const ::i32_rectangle &rectangleUpdate, ::draw2d::region *prgnUpdate, ::u32 flags)
   {

      //if (m_bDestroyImplOnly)
      //{

      //   return false;

      //}

      auto puserinteraction = user_interaction();

      if (!puserinteraction->is_window_visible(::user::e_layout_sketch))
      {

         return true;

      }

      if (!(_get_ex_style() & WS_EX_LAYERED))
      {

         ::RedrawWindow(::as_HWND(this->operating_system_window()), nullptr, nullptr, flags);

      }

      if (flags & RDW_UPDATENOW)
      {


         //if (GetExStyle() & WS_EX_LAYERED)
         {

            //_001UpdateWindow();

            //return true;

         }
         //else
         //{

         //   if (!is_window_visible() && !m_bShowFlags)
         //      return false;

         //   if (!is_window_visible())
         //   {

         //      if (m_iShowFlags & SWP_SHOWWINDOW)
         //      {

         //         display(e_display_normal);

         //      }

         //   }

         //   return ::set_need_redraw(::as_HWND(this->operating_system_window()), pRectUpdate, prgnUpdate == nullptr ? nullptr : (HRGN)prgnUpdate->get_os_data(),

         //      flags | RDW_NOERASE | RDW_NOFRAME | RDW_INVALIDATE) != false;

         //}

      }
      else
      {

         puserinteraction->set_need_redraw();

      }

      return true;

   }


   bool window::EnableScrollBar(::i32 nSBFlags, ::u32 nArrowFlags)
   {

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

      return ::EnableScrollBar(::as_HWND(this->operating_system_window()), nSBFlags, nArrowFlags) != false;

   }


   //bool window::DrawAnimatedRects(::i32 idAni, const LPRECTprcFrom, const LPRECTlprcTo)

   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   return ::DrawAnimatedRects(::as_HWND(this->operating_system_window()), idAni, prcFrom, lprcTo) != false;


   //}

   bool window::DrawCaption(::draw2d::graphics_pointer &pdraw2dgraphics, const i32_rectangle &prc, ::u32 uFlags)

   {

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

      throw ::interface_only();
      return false;
      //      return ::DrawCaption(::as_HWND(this->operating_system_window()), (HDC)(dynamic_cast<::windows::graphics * >(pdraw2dgraphics))->_HWND(), prc, uFlags) != false;


   }


   bool window::is_this_enabled()
   {

      return ::IsWindowEnabled(::as_HWND(this->operating_system_window())) != false;

   }


   void window::enable_window(bool bEnable)
   {

      BOOL bStateOk = ::EnableWindow(::as_HWND(this->operating_system_window()), bEnable);


      if (is_different(bStateOk, bEnable))
      {

         debugf("EnableWindow has change enabled state");

      }
      else
      {

         debugf("EnableWindow hasn't change enabled state");

      }

   }


   //void window::set_focus()
   //{

   //   HWND hwnd = ::as_HWND(this->operating_system_window());

   //   if (!::XXXSetFocus(hwnd))
   //   {

   //      return ::error_failed;
   //
   //   }

   //   return ::success;

   //}


   //bool window::XXXSetFocus()
   //{

   //   if (!::IsWindow(::as_HWND(this->operating_system_window())))
   //   {

   //      return false;

   //   }

   //   if (!::IsWindowVisible(::as_HWND(this->operating_system_window())))
   //   {

   //      return false;

   //   }

   //   puserinteraction->post_procedure(__routine([this]()
   //      {

   //         HWND hwnd = ::XXXSetFocus(::as_HWND(this->operating_system_window()));

   //         ::output_debug_string("::windowing_win32::window::XXXSetFocus ::XXXSetFocus(" + ::hex::lower_from((iptr)hwnd) + ")");

   //         return ::success;

   //      }));

   //   return true;

   //}


   //::user::interaction * window::get_desktop_window()
   //{

   //   return psystem->ui_from_handle(::get_desktop_window());

   //}


   // helper for radio buttons
   //::i32 window::GetCheckedRadioButton(::i32 nIDFirstButton, ::i32 nIDLastButton)
   //{
   //   for (::i32 nID = nIDFirstButton; nID <= nIDLastButton; nID++)
   //   {
   //      if (IsDlgButtonChecked(nID))
   //         return nID; // atom that matched
   //   }
   //   return 0; // invalid ID
   //}


   //void window::CheckDlgButton(::i32 nIDButton, ::u32 nCheck)
   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   ::CheckDlgButton(::as_HWND(this->operating_system_window()), nIDButton, nCheck);

   //}


   //void window::CheckRadioButton(::i32 nIDFirstButton, ::i32 nIDLastButton, ::i32 nIDCheckButton)
   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   ::CheckRadioButton(::as_HWND(this->operating_system_window()), nIDFirstButton, nIDLastButton, nIDCheckButton);

   //}


   //::i32 window::DlgDirList(TCHAR * pPathSpec, ::i32 nIDListBox, ::i32 nIDStaticPath, ::u32 nFileType)

   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   return ::DlgDirList(::as_HWND(this->operating_system_window()), pPathSpec, nIDListBox, nIDStaticPath, nFileType);


   //}


   //::i32 window::DlgDirListComboBox(TCHAR * pPathSpec, ::i32 nIDComboBox, ::i32 nIDStaticPath, ::u32 nFileType)

   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   return ::DlgDirListComboBox(::as_HWND(this->operating_system_window()), pPathSpec, nIDComboBox, nIDStaticPath, nFileType);


   //}


   //bool window::DlgDirSelect(TCHAR * pString, ::i32 nSize, ::i32 nIDListBox)

   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   return ::DlgDirSelectEx(::as_HWND(this->operating_system_window()), pString, nSize, nIDListBox) != false;


   //}


   //bool window::DlgDirSelectComboBox(TCHAR * pString, ::i32 nSize, ::i32 nIDComboBox)

   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   return ::DlgDirSelectComboBoxEx(::as_HWND(this->operating_system_window()), pString, nSize, nIDComboBox) != false;


   //}


   //void window::get_child_by_id(atom atom, hwnd * poswindow_) const
   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   ASSERT(poswindow_ != nullptr);

   //   *poswindow_ = ::GetDlgItem(((window *)this)->_HWND(), (::i32)atom);

   //}


   //::u32 window::GetChildByIdInt(::i32 nID, BOOL * pTrans, bool bSigned) const

   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   return ::GetDlgItemInt(((window *)this)->_HWND(), nID, pTrans, bSigned);


   //}


   //::i32 window::GetChildByIdText(::i32 nID, TCHAR * pStr, ::i32 nMaxCount) const

   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   return ::GetDlgItemText(((window *)this)->_HWND(), nID, pStr, nMaxCount);


   //}


   //::user::window * window::GetNextDlgGroupItem(::user::window * pWndCtl, bool bPrevious) const
   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   return psystem->ui_from_handle(::GetNextDlgGroupItem(((window *)this)->_HWND(), pWndCtl->_HWND(), bPrevious));

   //}


   //::user::window * window::GetNextDlgTabItem(::user::window * pWndCtl, bool bPrevious) const
   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   return psystem->ui_from_handle(::GetNextDlgTabItem(((window *)this)->_HWND(), pWndCtl->_HWND(), bPrevious));

   //}


   //::u32 window::IsDlgButtonChecked(::i32 nIDButton) const
   //{
   //   ASSERT(::IsWindow(((window *)this)->_HWND()));
   //   return ::IsDlgButtonChecked(((window *)this)->_HWND(), nIDButton);
   //}


   //lparam window::SendDlgItemMessage(::i32 nID, ::u32 message, wparam wParam, lparam lParam)
   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   return ::SendDlgItemMessage(((window *)this)->_HWND(), message, message, wParam, lParam);

   //}


   //void window::SetDlgItemInt(::i32 nID, ::u32 nValue, bool bSigned)
   //{
   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
   //   ::SetDlgItemInt(::as_HWND(this->operating_system_window()), nID, nValue, bSigned);
   //}
   //void window::SetDlgItemText(::i32 nID, const ::scoped_string & scopedstrString)

   //{
   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
   //   ::SetDlgItemTextW(::as_HWND(this->operating_system_window()), nID, wstring(pszString));

   //}
   //::i32 window::ScrollWindowEx(::i32 dx, ::i32 dy,
   //   const ::i32_rectangle * pRectScroll, const ::i32_rectangle * lpRectClip,

   //   ::draw2d::region * prgnUpdate, ::i32_rectangle * pRectUpdate, ::u32 flags)

   //{

   //   //ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
   //   //return ::ScrollWindowEx(::as_HWND(this->operating_system_window()), dx, dy, pRectScroll, lpRectClip,

   //   //                        (HRGN)prgnUpdate->get_os_data(), pRectUpdate, flags);

   //   return 0;


   //}

   //void window::ShowScrollBar(::u32 nBar, bool bShow)
   //{
   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
   //   ::ShowScrollBar(::as_HWND(this->operating_system_window()), nBar, bShow);
   //}
   //::user::interaction * window::ChildWindowFromPoint(const ::i32_point & point)
   //{
   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   return  psystem->ui_from_handle(::ChildWindowFromPoint(::as_HWND(this->operating_system_window()), i32_point));


   //}

   //::user::interaction * window::ChildWindowFromPoint(const ::i32_point & point, ::u32 nFlags)
   //{
   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   return  psystem->ui_from_handle(::ChildWindowFromPointEx(::as_HWND(this->operating_system_window()), point, nFlags));


   //}


   ::windowing::window *window::get_next_window(::u32 nFlag)
   {

      HWND hwnd = ::as_HWND(this->operating_system_window());

      HWND hwndNext = ::GetNextWindow(hwnd, nFlag);

      auto pwin32windowing = win32_windowing();

      auto pwindowNext = pwin32windowing->_window(hwndNext);

      return pwindowNext;

   }


   ::windowing::window *window::get_top_window()
   {

      HWND hwnd = ::as_HWND(this->operating_system_window());

      HWND hwndTop = ::GetTopWindow(hwnd);

      auto pwin32windowing = win32_windowing();

      auto pwindowTop = pwin32windowing->_window(hwndTop);

      return pwindowTop;

   }


   ::windowing::window *window::get_window(::u32 nCmd)
   {

      HWND hwnd = ::as_HWND(this->operating_system_window());

      HWND hwndGet = ::GetWindow(hwnd, nCmd);

      auto pwin32windowing = win32_windowing();

      auto pwindowGet = pwin32windowing->_window(hwndGet);

      return pwindowGet;

   }


   ::windowing::window *window::get_last_active_popup()
   {

      HWND hwnd = ::as_HWND(this->operating_system_window());

      HWND hwndLastActivePopup = ::GetLastActivePopup(hwnd);

      auto pwin32windowing = win32_windowing();

      auto pwindowLastActivePopup = pwin32windowing->_window(hwndLastActivePopup);

      return pwindowLastActivePopup;

   }


   //bool window::FlashWindow(bool bInvert)
   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   return ::FlashWindow(::as_HWND(this->operating_system_window()), bInvert) != false;

   //}


   //bool window::ChangeClipboardChain(hwnd oswindow_Next)
   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   return ::ChangeClipboardChain(::as_HWND(this->operating_system_window()), oswindow_Next) != false;

   //}


   //hwnd window::SetClipboardImpacter()
   //{

   //   ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

   //   return ::SetClipboardImpacter(::as_HWND(this->operating_system_window()));

   //}


   //bool window::open_clipboard()
   //{

   //   if (m_bClipboardOpened)
   //   {

   //      return true;

   //   }

   //   if (!::OpenClipboard(::as_HWND(this->operating_system_window())))
   //   {

   //      return false;

   //   }

   //   m_bClipboardOpened = true;

   //   return true;

   //}


   //bool window::close_clipboard()
   //{

   //   if (!m_bClipboardOpened)
   //   {

   //      return false;

   //   }

   //   if (!::CloseClipboard())
   //   {

   //      return false;

   //   }

   //   m_bClipboardOpened = false;

   //   return true;

   //}


   //::user::interaction * window::GetOpenClipboardWindow()
   //{

   //   return psystem->ui_from_handle(::GetOpenClipboardWindow());

   //}


   //::user::interaction * window::GetClipboardOwner()
   //{

   //   return psystem->ui_from_handle(::GetClipboardOwner());

   //}


   //::user::interaction * window::GetClipboardImpacter()
   //{

   //   return psystem->ui_from_handle(::GetClipboardImpacter());

   //}


   i32_point window::GetCaretPos()
   {

      ::i32_point point;

      ::GetCaretPos((POINT *)&point);

      return point;

   }


   void window::SetCaretPos(const ::i32_point &point)
   {

      ::SetCaretPos(point.x, point.y);

   }


   void window::HideCaret()
   {

      ::HideCaret(::as_HWND(this->operating_system_window()));

   }


   void window::ShowCaret()
   {

      ::ShowCaret(::as_HWND(this->operating_system_window()));

   }


   //hicon window::SetIcon(hicon hIcon, bool bBigIcon)
   //{

   //   return (hicon)send_message(WM_SETICON, bBigIcon, (lparam)hIcon);

   //}

   //hicon window::GetIcon(bool bBigIcon) const
   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   return (hicon)const_cast <::windowing_win32::window *> (this)->send_message(WM_GETICON, bBigIcon);

   //}

   //void window::Print(::draw2d::graphics_pointer & pdraw2dgraphics, ::u32 dwFlags) const
   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   throw ::interface_only();
   //   //      const_cast < ::windowing_win32::window * > (this)->send_message(WM_PRINT, (wparam)(dynamic_cast<::windows::graphics * >(pdraw2dgraphics))->_HWND(), (lparam) dwFlags);

   //}

   //void window::PrintClient(::draw2d::graphics_pointer & pdraw2dgraphics, ::u32 dwFlags) const
   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   throw ::interface_only();
   //   //const_cast < ::windowing_win32::window * > (this)->send_message(WM_PRINTCLIENT, (wparam)(dynamic_cast<::windows::graphics * >(pdraw2dgraphics))->_HWND(), (lparam) dwFlags);

   //}

   //bool window::SetWindowContextHelpId(::u32 dwContextHelpId)
   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   return ::SetWindowContextHelpId(((window *)this)->_HWND(), dwContextHelpId) != false;

   //}

   //::u32 window::GetWindowContextHelpId() const
   //{

   //   ASSERT(::IsWindow(((window *)this)->_HWND()));

   //   return ::GetWindowContextHelpId(((window *)this)->_HWND());

   //}


   // Default message map_base implementations
   //void window::OnActivateApp(bool, ::u32)
   //{
   //   Default();
   //}
   //void window::OnActivate(::u32, ::user::window *, bool)
   //{
   //   Default();
   //}
   //void window::OnCancelMode()
   //{
   //   Default();
   //}
   //void window::OnChildActivate()
   //{
   //   Default();
   //}
   //void window::OnClose()
   //{
   //   Default();
   //}
   //void window::OnContextMenu(::user::window *, i32_point)
   //{
   //   Default();
   //}

   //bool window::OnCopyData(::user::window *, COPYDATASTRUCT*)
   //{

   //   return Default() != false;

   //}

   //void window::OnEnable(bool)
   //{
   //   Default();
   //}
   //void window::OnEndSession(bool)
   //{
   //   Default();
   //}

   //bool window::OnEraseBkgnd(::draw2d::graphics *)
   //{

   //   return Default() != false;

   //}

   //void window::OnGetMinMaxInfo(MINMAXINFO*)
   //{
   //   Default();
   //}
   //void window::OnIconEraseBkgnd(::draw2d::graphics *)
   //{
   //   Default();
   //}


   //void window::on_message_set_focus(::message::message * pmessage)
   //{

   //   //m_bFocusImpl = true;

   //   //if (!m_bSystemCaret)
   //   //{

   //   //   m_bSystemCaret = true;

   //   //}

   //}


   //void window::on_message_kill_focus(::message::message * pmessage)
   //{

   //   //m_bFocusImpl = false;

   //   //if (m_bSystemCaret)
   //   //{

   //   //   m_bSystemCaret = false;

   //   //   ::DestroyCaret();

   //   //}

   //}


   //lresult window::OnMenuChar(::u32, ::u32, ::user::menu*)
   //{

   //   return Default();

   //}


   //void window::OnMenuSelect(::u32, ::u32, HMENU)
   //{

   //   Default();

   //}


   //void window::OnMove(::i32, ::i32)
   //{

   //   Default();

   //}


   //hcursor window::OnQueryDragIcon()
   //{

   //   return (hcursor)Default();

   //}

   //bool window::OnQueryEndSession()
   //{

   //   return Default() != false;

   //}

   //bool window::OnQueryNewPalette()
   //{

   //   return Default() != false;

   //}

   //bool window::OnQueryOpen()
   //{

   //   return Default() != false;

   //}

   //void window::on_message_set_cursor(::message::message * pmessage)
   //{

   //   if (m_pcursor != nullptr)
   //   {

   //      set_cursor(m_pcursor);

   //      pmessage->m_lresult = TRUE;

   //      pmessage->m_bRet = true;

   //   }

   //}


   //void window::OnShowWindow(bool, ::u32)
   //{

   //   Default();

   //}


   //void window::OnSize(::u32, ::i32, ::i32)
   //{

   //   Default();

   //}


   //void window::OnTCard(::u32, ::u32)
   //{

   //   Default();

   //}


   void window::_001OnWindowPosChanging(::message::message *pmessage)
   {

      auto pwindowpos = (WINDOWPOS *)(void *)pmessage->m_lparam.m_lparam;

      if (!pwindowpos
         || (pwindowpos->flags & SWP_NOMOVE)
         || (pwindowpos->flags & SWP_NOSIZE))
      {

         return;

      }

      auto puserinteraction = user_interaction();

      if (!puserinteraction
         || !puserinteraction->is_window_resizing()
         || !(_get_ex_style() & WS_EX_LAYERED)
         || platform_application()->use_gpu_swap_chain())
      {

         return;

      }

      RECT rectangleNative{};

      if (!::GetWindowRect(::as_HWND(this->operating_system_window()), &rectangleNative))
      {

         return;

      }

      // A custom left-edge resize changes x and cx together. Preserve the
      // already displayed right edge at the native transaction boundary, even
      // if a stale or partially initialized rectangle reaches Windows. A right-
      // edge resize leaves x unchanged and therefore does not enter this path.
      if (pwindowpos->x != rectangleNative.left)
      {

         auto cxAnchored = rectangleNative.right - pwindowpos->x;

         if (cxAnchored > 0)
         {

#if defined(_DEBUG)

            if (pwindowpos->cx != cxAnchored)
            {

               informationf(
                  "LEFT_RESIZE_NATIVE_ANCHOR current=(%ld,%ld)-(%ld,%ld) "
                  "incoming=(%d,%d,%d,%d) correctedRight=%ld incomingRight=%d",
                  rectangleNative.left,
                  rectangleNative.top,
                  rectangleNative.right,
                  rectangleNative.bottom,
                  pwindowpos->x,
                  pwindowpos->y,
                  pwindowpos->cx,
                  pwindowpos->cy,
                  rectangleNative.right,
                  pwindowpos->x + pwindowpos->cx);

            }

#endif

            pwindowpos->cx = cxAnchored;

         }

      }


   }


   void window::_001OnWindowPosChanged(::message::message *pmessage)
   {

      WINDOWPOS *pwindowpos = (WINDOWPOS *)pmessage->m_lparam.m_lparam;

      output_debug_string("\ninteraction_impl::_001OnWindowPosChanged");

      if (::IsIconic(::as_HWND(this->operating_system_window())))
      {

         auto puserinteraction = user_interaction();

         if (puserinteraction->const_layout().sketch().display() != ::e_display_iconic)
         {

            output_debug_string(" IsIconic or not IsIconic, thats the question window::_001OnWindowPosChanged");

         }

      }
      else if (::IsZoomed(::as_HWND(this->operating_system_window())))
      {

         auto puserinteraction = user_interaction();

         if (puserinteraction->const_layout().window().display() != ::e_display_zoomed)
         {

            output_debug_string(" IsZoomed or not IsZoomed, thats the question window::_001OnWindowPosChanged");

         }

      }


      //if (m_bDestroyImplOnly)
      //{

      //   return;

      //}

      auto puserinteraction = user_interaction();

      if (puserinteraction->layout().m_eflag)
      {

         return;

      }

      ::i32_point point(pwindowpos->x, pwindowpos->y);

      bool bMove = false;

      if (puserinteraction->const_layout().sketch().origin() != point)
      {

         if (puserinteraction->const_layout().is_moving())
         {

            information() << "Window is Moving :: on_message_move";

         }

         puserinteraction->const_layout().sketch().origin() = point;

         bMove = true;

      }

      ::i32_size size(pwindowpos->cx, pwindowpos->cy);

      bool bSize = false;

      if (puserinteraction->const_layout().sketch().size() != size)
      {

         puserinteraction->const_layout().sketch().size() = size;

         bSize = true;

      }

      if (bMove)
      {

         puserinteraction->set_reposition();

         puserinteraction->set_need_redraw();

      }

      if (bSize)
      {

         puserinteraction->set_need_layout();

      }

      if (bMove || bSize)
      {

         puserinteraction->set_need_redraw();

      }


      pmessage->m_bRet = true;

   }


   //void window::_001OnGetMinMaxInfo(::message::message * pmessage)
   //{

   //   ::pointer<::message::message>pmessage(pmessage);

   //}

   //   void window::OnDropFiles(HDROP)
   //   {
   //      Default();
   //   }
   //   void window::OnPaletteIsChanging(::user::window *)
   //   {
   //      Default();
   //   }
   //
   //   bool window::OnNcActivate(bool)
   //   {
   //
   //      return Default() != false;
   //
   //   }
   //
   //   void window::OnNcCalcSize(bool, NCCALCSIZE_PARAMS*)
   //   {
   //      Default();
   //   }
   //
   //   bool window::OnNcCreate(::user::system *)
   //   {
   //
   //      return Default() != false;
   //
   //   }
   //
   //   lresult window::OnNcHitTest(const i32_point & )
   //   {
   //      return Default();
   //   }
   //   void window::OnNcLButtonDblClk(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnNcLButtonDown(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnNcLButtonUp(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnNcMButtonDblClk(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnNcMButtonDown(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnNcMButtonUp(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnNcMouseMove(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnNcPaint()
   //   {
   //      Default();
   //   }
   //   void window::OnNcRButtonDblClk(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnNcRButtonDown(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnNcRButtonUp(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnSysChar(::u32, ::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnSysCommand(::u32, lparam)
   //   {
   //      Default();
   //   }
   //   void window::OnSysDeadChar(::u32, ::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnSysKeyDown(::u32, ::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnSysKeyUp(::u32, ::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnCompacting(::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnFontChange()
   //   {
   //      Default();
   //   }
   //   void window::OnPaletteChanged(::user::window *)
   //   {
   //      Default();
   //   }
   //   void window::OnSpoolerStatus(::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnTimeChange()
   //   {
   //      Default();
   //   }
   //   void window::OnChar(::u32, ::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnDeadChar(::u32, ::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnKeyDown(::u32, ::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnKeyUp(::u32, ::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnLButtonDblClk(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnLButtonDown(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnLButtonUp(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnMButtonDblClk(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnMButtonDown(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnMButtonUp(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   ::i32 window::OnMouseActivate(::user::window *, ::u32, ::u32)
   //   {
   //      return (::i32)Default();
   //   }
   //   void window::OnMouseMove(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //
   //   bool window::OnMouseWheel(::u32, ::i16, const i32_point&)
   //   {
   //
   //      return Default() != false;
   //
   //   }
   //
   //   lresult window::OnRegisteredMouseWheel(wparam, lparam)
   //   {
   //      return Default();
   //   }
   //   void window::OnRButtonDblClk(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnRButtonDown(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnRButtonUp(::u32, const i32_point&)
   //   {
   //      Default();
   //   }
   //   void window::OnTimer(uptr)
   //   {
   //      Default();
   //   }
   //   void window::OnInitMenu(::user::menu*)
   //   {
   //      Default();
   //   }
   //   void window::OnInitMenuPopup(::user::menu*, ::u32, bool)
   //   {
   //      Default();
   //   }
   //   void window::OnAskCbFormatName(__in ::u32 nMaxCount, __out_ecount_z(nMaxCount) ::i8 * pszName)
   //   {
   //      (nMaxCount);
   //      if (nMaxCount > 0)
   //      {
   //         /* defwindow proc should do this for us, but to be safe, we'hi do it here too */
   //         pszName[0] = '\0';
   //      }
   //      Default();
   //   }
   //   void window::OnChangeCbChain(hwnd, hwnd)
   //   {
   //      Default();
   //   }
   //   void window::OnDestroyClipboard()
   //   {
   //      Default();
   //   }
   //   void window::OnDrawClipboard()
   //   {
   //      Default();
   //   }
   //   void window::OnHScrollClipboard(::user::window *, ::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnPaintClipboard(::user::window *, HGLOBAL)
   //   {
   //      Default();
   //   }
   //   void window::OnRenderAllFormats()
   //   {
   //      Default();
   //   }
   //   void window::OnRenderFormat(::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnSizeClipboard(::user::window *, HGLOBAL)
   //   {
   //      Default();
   //   }
   //   void window::OnVScrollClipboard(::user::window *, ::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   ::u32 window::OnGetDlgCode()
   //   {
   //      return (::u32)Default();
   //   }
   //   void window::OnMDIActivate(bool, ::user::window *, ::user::window *)
   //   {
   //      Default();
   //   }
   //   void window::OnEnterMenuLoop(bool)
   //   {
   //      Default();
   //   }
   //   void window::OnExitMenuLoop(bool)
   //   {
   //      Default();
   //   }
   //// Win4 support
   //   void window::OnStyleChanged(::i32, LPSTYLESTRUCT)
   //   {
   //      Default();
   //   }
   //   void window::OnStyleChanging(::i32, LPSTYLESTRUCT)
   //   {
   //      Default();
   //   }
   //   void window::OnSizing(::u32, ::i32_rectangle *)
   //   {
   //      Default();
   //   }
   //   void window::OnMoving(::u32, ::i32_rectangle *)
   //   {
   //      Default();
   //   }
   //   void window::OnCaptureChanged(::user::window *)
   //   {
   //      Default();
   //   }
   //
   //   bool window::OnDeviceChange(::u32, uptr)
   //   {
   //
   //      return Default() != false;
   //
   //   }
   //
   //   void window::OnWinIniChange(const ::string &)
   //   {
   //      Default();
   //   }
   //   void window::OnChangeUIState(::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   void window::OnUpdateUIState(::u32, ::u32)
   //   {
   //      Default();
   //   }
   //   ::u32 window::OnQueryUIState()
   //   {
   //      return (::u32)Default();
   //   }

   // window dialog data support
   //    void window::do_data_exchange(CDataExchange*)
   //   { } // default does nothing

   // window modality support

   void window::BeginModalState()
   {

      ::EnableWindow(::as_HWND(this->operating_system_window()), false);

   }


   void window::EndModalState()
   {

      ::EnableWindow(::as_HWND(this->operating_system_window()), true);

   }


   // frame_window
   /*    void frame_window::DelayUpdateFrameTitle()
   { m_nIdleFlags |= idleTitle; }
   void frame_window::DelayRecalcLayout(bool bNotify)
   { m_nIdleFlags |= (idleLayout | (bNotify ? idleNotify : 0)); };
   bool frame_window::InModalState() const
   { return m_cModalStack != 0; }
   void frame_window::set_title(const ::scoped_string & scopedstrTitle)

   { m_strTitle = pszTitle; }

   string frame_window::get_title() const
   { return m_strTitle; }
   */


   void window::CloseWindow()
   {
      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));
      ::CloseWindow(::as_HWND(this->operating_system_window()));
   }


   bool window::OpenIcon()
   {

      ASSERT(::IsWindow(::as_HWND(this->operating_system_window())));

      return ::OpenIcon(::as_HWND(this->operating_system_window())) != false;

   }


   //////////////////////////////////////////////////////////////////////////////
   //// UI related window functions


   //hwnd window::get_safe_owner(hwnd hParent, hwnd * pWndTop)
   //{
   //   // get window to start with
   //   HWND hwnd = hParent;
   //   if (hwnd == nullptr)
   //   {
   //      /* trans      ::pointer<::user::frame_window>pFrame = channel::GetRoutingFrame_();
   //      if (pFrame != nullptr)
   //      hwnd = pFrame->_HWND();
   //      else
   //      hwnd = psystem->m_puiMain->_HWND();*/
   //   }

   //   // a popup window cannot be owned by a child window
   //   while (hwnd != nullptr && (::GetWindowLong(hwnd, GWL_STYLE) & WS_CHILD))
   //   {

   //      hwnd = ::GetParent(hwnd);

   //   }

   //   // determine toplevel window to disable as well
   //   ::hwnd oswindow_Top = hwnd;
   //   ::hwnd oswindow_Temp = hwnd;
   //   for (;;)
   //   {
   //      if (oswindow_Temp == nullptr)
   //         break;
   //      else
   //         oswindow_Top = oswindow_Temp;
   //      oswindow_Temp = ::GetParent(oswindow_Top);
   //   }

   //   // get last active popup of first non-child that was found
   //   if (hParent == nullptr && hwnd != nullptr)
   //      hwnd = ::GetLastActivePopup(hwnd);

   //   // disable and store top level parent window if specified
   //   if (pWndTop != nullptr)
   //   {
   //      if (oswindow_Top != nullptr && ::IsWindowEnabled(oswindow_Top) && oswindow_Top != hwnd)
   //      {
   //         *pWndTop = oswindow_Top;
   //         ::EnableWindow(oswindow_Top, false);
   //      }
   //      else
   //         *pWndTop = nullptr;
   //   }

   //   return hwnd;    // return the owner as hwnd
   //}


   //lresult CALLBACK __cbt_filter_hook(::i32 code, wparam wParam, lparam lParam)
   //{

   //   if (code != HCBT_CREATEWND)
   //   {

   //      goto call_next_hook;

   //   }

   //   ASSERT(lParam != 0);

   //   ::user::system * pcs = (::user::system *) ((LPCBT_CREATEWND)lParam)->lpcs;

   //   ASSERT(pcs != nullptr);

   //   ::windowing_win32::window * puserinteraction = thread_set("wnd_init");

   //   if (puserinteraction != nullptr || (!(pcs->style & WS_CHILD)))
   //   {

   //      thread_set("wnd_init") = nullptr;

   //      // Note: special check to avoid subclassing the IME window
   //      //if (gen_DBCS)
   //      {
   //         // check for cheap CS_IME style first...
   //         if (GetClassLongW((hwnd)wParam, GCL_STYLE) & CS_IME)
   //         {

   //            goto call_next_hook;

   //         }

   //         const wchar_t * pszClassName;

   //         wchar_t szClassName[128] = {};

   //         if(uptr(pcs->lpszClass) > 0xffff)
   //         {

   //            pszClassName = pcs->lpszClass;

   //         }
   //         else
   //         {

   //            ::GlobalGetAtomNameW((ATOM)(uptr)pcs->lpszClass, szClassName, _countof(szClassName));

   //            pszClassName = szClassName;

   //         }

   //         // a little more expensive to test this way, but necessary...
   //         if (wide_find_string_case_insensitive(pszClassName, L"ime") != 0)
   //         {
   //
   //            goto call_next_hook;

   //         }

   //      }

   //      ASSERT(wParam != 0);

   //      ::HWND hwnd = (::hwnd) wParam;

   //      if (puserinteraction != nullptr)
   //      {

   //         ASSERT(oswindow_get(hwnd) == nullptr);

   //         puserinteraction->puserinteraction->m_pwindow = puserinteraction;

   //         puserinteraction->attach(hwnd);

   //         puserinteraction->pre_subclass_window();

   //         WNDPROC * ppuserinteractionprocSuper = puserinteraction->GetSuperWndProcAddr();

   //         ASSERT(ppuserinteractionprocSuper != nullptr);

   //         WNDPROC puserinteractionprocOld = (WNDPROC)SetWindowLongPtrW(hwnd, GWLP_WNDPROC, (uptr)get_window_procedure();

   //         ASSERT(puserinteractionprocOld != nullptr);

   //         if (puserinteractionprocOld != get_window_procedure())
   //         {

   //            *ppuserinteractionprocSuper = puserinteractionprocOld;

   //         }

   //      }

   //   }

   //call_next_hook:

   //   lresult lResult = CallNextHookEx(t_hHookOldCbtFilter, code, wParam, lParam);

   //   return lResult;

   //}


   // void window::_001OnEraseBkgnd(::message::message * pmessage)
   // {
   //    ::pointer<::message::erase_bkgnd>perasebkgnd(pmessage);
   //    perasebkgnd->m_bRet = true;
   //    perasebkgnd->set_result(true);
   // }


   void window::on_message_get_icon(::message::message *pmessage)
   {

      if (pmessage->m_wparam == ICON_BIG)
      {

         if (m_picon)
         {

            ::i32_size size;

            size.cx = GetSystemMetrics(SM_CXICON);
            size.cy = GetSystemMetrics(SM_CYICON);

            HICON hicon = (HICON)m_picon->get_os_data(size);

            pmessage->m_lresult = (LRESULT)hicon;

            pmessage->m_bRet = true;

         }

      }
      else if (pmessage->m_wparam == ICON_SMALL
               || pmessage->m_wparam == ICON_SMALL2)
      {

         if (m_picon)
         {

            ::i32_size size;

            size.cx = GetSystemMetrics(SM_CXSMICON);
            size.cy = GetSystemMetrics(SM_CYSMICON);

            HICON hicon = (HICON)m_picon->get_os_data(size);

            pmessage->m_lresult = (LRESULT)hicon;

            pmessage->m_bRet = true;

         }

      }

   }


   void window::track_mouse_hover()
   {

      if (m_bTransparentMouseEvents)
      {

         m_bTrackMouseLeave = true;

         return;

      }

      TRACKMOUSEEVENT tme = {sizeof(tme)};
      tme.dwFlags = TME_LEAVE;
      tme.hwndTrack = ::as_HWND(this->operating_system_window());
      TrackMouseEvent(&tme);

      track_mouse_leave();

   }


   //void window::set_origin(::draw2d::graphics_pointer & pdraw2dgraphics)
   //{

   //   // graphics will be already set its impact port to the window for linux - cairo with xlib

   //   pdraw2dgraphics->set_origin(::i32_point());

   //}


   void window::on_set_parent(::user::interaction *puserinteraction)
   {

      throw ::interface_only();
   }


   bool window::get_rect_normal(::i32_rectangle *prectangle)
   {

      throw ::interface_only();
      return false;
   }


   //// virtual void register_drop_target();
   //void window::show_task(bool bShow)
   //{

   //   throw ::interface_only();

   //}
   //


   void window::_window_show_change_visibility(::e_display edisplay, const ::user::activation &useractivation)
   {

      throw ::interface_only();

   }


   /*

/*   void window::_001DeferPaintLayeredWindowBackground(::image::image * pimage)
   {


   }

   */


   //bool window::get_rect_normal(::i32_rectangle * prectangle)

   //{

   //   WINDOWPLACEMENT wp;

   //   zero(wp);

   //   if (!GetWindowPlacement(&wp))
   //      return false;

   //   *prectangle = wp.rcNormalPosition;


   //   return true;

   //}


   //DWORD WINAPI drop_target(LPVOID i32_point)
   //{

   //   window * pimpl = (window *)i32_point;

   //   HRESULT hr = OleInitialize(nullptr);

   //   hr = ::RegisterDragDrop(::as_HWND(this->operating_system_window()), pimpl);

   //   if (SUCCEEDED(CoCreateInstance(CLSID_DragDropHelper, nullptr,
   //      CLSCTX_INPROC_SERVER,
   //      IID_IDropTargetHelper,
   //      (void **)&m_piDropHelper)))
   //   {
   //      m_bUseDnDHelper = true;
   //   }

   //   MSG msg;

   //   while (::GetMessage(&msg, nullptr, 0, 0xffffffffu))
   //   {

   //      TranslateMessage(&msg);

   //      DispatchMessage(&msg);

   //   }

   //   return 0;

   //}


   //void window::register_drop_target()
   //{
   //   m_bUseDnDHelper = false;

   //   ::CreateThread(nullptr, 0, drop_target, this, 0, nullptr);


   //}


   void window::show_task(bool bShowTaskBar)
   {

      synchronous_lock synchronouslock(synchronization());

      // https://www.daniweb.com/programming/software-development/threads/457564/mfc-application-disablehide-taskbar-icon

      set_tool_window(!bShowTaskBar);

      node()->defer_co_initialize_ex(false);

      comptr<ITaskbarList> tasklist;

      HRESULT hr = tasklist.CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER);

      if (SUCCEEDED(hr) && SUCCEEDED(hr = tasklist->HrInit()))
      {

         if (bShowTaskBar)
         {

            hr = tasklist->AddTab(::as_HWND(this->operating_system_window()));

            informationf("result = %d", hr);

         }
         else
         {

            tasklist->DeleteTab(::as_HWND(this->operating_system_window()));

         }

      }

   }


   /*bool window::set_window_position(class ::user::zorder zorder, ::i32 x, ::i32 y, ::i32 cx, ::i32 cy, ::u32 nFlags)
   {

      if (!::user::window::set_window_position(zorder, x, y, cx, cy, nFlags))
      {

         return false;

      }

      if (!(GetExStyle() & WS_EX_LAYERED))
      {


         if (!::set_window_position(::as_HWND(this->operating_system_window()), zorder, x, y, cx, cy, nFlags))
         {

            return false;

         }

      }

      return true;

   }
*/


   //void window::window_show_change_visibility(::e_display edisplay, const ::user::activation & useractivation)
   //{

   //   ::user::window::window_show_change_visibility(edisplay, useractivation);

   //}


   void window::_001OnActivate(::message::message *pmessage)
   {

      BOOL enabled = false;

#if !defined(__REACTOS__)
      DwmIsCompositionEnabled(&enabled);
#endif

      //data->composition_enabled = enabled;

      if (enabled)
      {

         /* The u needs a frame to show a shadow, so give it the smallest amount of frame possible */

         MARGINS m = {0, 0, 0, 0};

         ::u32 dw = DWMNCRP_ENABLED;

         HWND hwnd = ::as_HWND(this->operating_system_window());

#if !defined(__REACTOS__)
         DwmExtendFrameIntoClientArea(hwnd, &m);
#endif

#if !defined(__REACTOS__)
         DwmSetWindowAttribute(hwnd, DWMWA_NCRENDERING_POLICY, &dw, sizeof(::u32));
#endif

      }
      else
      {

      }

   }


   void window::_001OnDwmNcRenderingChanged(::message::message *pmessage)
   {

      //#ifdef WINDOWS_DESKTOP

      wparam wparam;

      lparam lparam;

      wparam = pmessage->m_wparam;

      lparam = pmessage->m_lparam;

      //return Default();

      BOOL enabled = false;

#if !defined(__REACTOS__)
      DwmIsCompositionEnabled(&enabled);
#endif

      //data->composition_enabled = enabled;

      if (enabled)
      {

         /* The u needs a frame to show a shadow, so give it the smallest amount of frame possible */

         MARGINS m = {0, 0, 0, 0};

         ::u32 dw = DWMNCRP_ENABLED;

         HWND hwnd = ::as_HWND(this->operating_system_window());

#if !defined(__REACTOS__)
         DwmExtendFrameIntoClientArea(hwnd, &m);
#endif

#if !defined(__REACTOS__)
         DwmSetWindowAttribute(hwnd, DWMWA_NCRENDERING_POLICY, &dw, sizeof(::u32));
#endif

      }
      else
      {

      }

      //update_region(data);
      //      long dwEx = ::GetWindowLong(GetSafeHwnd(),GWL_EXSTYLE);
      //      dwEx &= ~(WS_EX_LAYERED);
      //      ::SetWindowLong(GetSafeHwnd(),GWL_EXSTYLE,dwEx);
      //      ::InvalidateRect(GetSafeHwnd(),nullptr,true);
      //      ::UpdateWindow(GetSafeHwnd());
      //      //MoveAnchorsImmediatelly(hwndDlg);
      pmessage->m_bRet = true;

      pmessage->m_lresult = 0;

      //#endif

   }


   void window::on_message_non_client_calculate_size(::message::message *pmessage)
   {

      ::pointer<::message::nc_calc_size> pcalcsize(pmessage);

      BOOL bCalcValidRects = pcalcsize->GetCalcValidRects();

      NCCALCSIZE_PARAMS *pncsp = (NCCALCSIZE_PARAMS *)pcalcsize->m_pNCCALCSIZE_PARAMS;

      // TODO: Add your message handler code here and/or call default
      //if(bCalcValidRects)
      //{
      //   informationf("1");
      //   pncsp->rgrc[0].left = lpncsp->lppos->x + 1;

      //   pncsp->rgrc[0].right = lpncsp->lppos->x + lpncsp->lppos->cx - 1;

      //   pncsp->rgrc[0].top = lpncsp->lppos->y + 32;

      //   pncsp->rgrc[0].bottom = lpncsp->lppos->y + lpncsp->lppos->cy - 1;

      //}
      //else
      //{
      //   CRect * prectangle = (CRect *) pncsp;

      //   prectangle->top += 32;
      //   prectangle->left++;
      //   prectangle->bottom--;
      //   prectangle->right--;

      //   informationf("2");
      //}
      const i32_rectangle &nonclient = pncsp->rgrc[0];

      //CMiniFrameWnd::OnNcCalcSize(bCalcValidRects, pncsp);

      const i32_rectangle &client = pncsp->rgrc[0];

      if (is_zoomed())
      {

         WINDOWINFO wi = {};
         wi.cbSize = sizeof(wi);

         HWND hwnd = ::as_HWND(this->operating_system_window());

         ::GetWindowInfo(hwnd, &wi);

         /* Maximized windows always have a non-client border that hangs over
         the edge of the screen, so the i32_size proposed by ::user::e_message_non_client_calc_size is
         fine. Just adjust the top border to erase the u title. */
         pncsp->rgrc[0].left = client.left;

         pncsp->rgrc[0].top = nonclient.top + wi.cyWindowBorders;

         pncsp->rgrc[0].right = client.right;

         pncsp->rgrc[0].bottom = client.bottom;


         HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY);
         MONITORINFO mi = {};
         mi.cbSize = sizeof(mi);
         GetMonitorInfoW(mon, &mi);

         /* If the client i32_rectangle is the same as the monitor's rectangle,
         the shell assumes that the u has gone fullscreen, so it erases
         the topmost attribute from any auto-hide appbars, making them
         inaccessible. To avoid this, reduce the i32_size of the client area by
         one pixel on a certain edge. The edge is chosen based on which side
         of the monitor is likely to contain an auto-hide appbar, so the
         missing client area is covered by it. */
         if (EqualRect(&pncsp->rgrc[0], &mi.rcMonitor))

         {
            if (has_autohide_appbar(ABE_BOTTOM, mi.rcMonitor))
               pncsp->rgrc[0].bottom--;

            else if (has_autohide_appbar(ABE_LEFT, mi.rcMonitor))
               pncsp->rgrc[0].left++;

            else if (has_autohide_appbar(ABE_TOP, mi.rcMonitor))
               pncsp->rgrc[0].top++;

            else if (has_autohide_appbar(ABE_RIGHT, mi.rcMonitor))
               pncsp->rgrc[0].right--;

         }
      }
      else
      {

         /* For the non-maximized case, set the output const i32_rectangle & to what it was
         before ::user::e_message_non_client_calc_size modified it. This will make the client i32_size the
         same as the non-client size. */
         ::copy(&pncsp->rgrc[0], &nonclient);

      }

      pcalcsize->m_lresult = 0;

      pcalcsize->m_bRet = true;

   }


   //void window::default_message_handler(::message::message * pmessage)
   //{

   //   if (::as_HWND(this->operating_system_window()); == nullptr)
   //   {

   //      return;

   //   }

   //   WNDPROC pfnWndProc = *GetSuperWndProcAddr();

   //   lresult lresult = 0;

   //   if (pfnWndProc == nullptr)
   //   {

   //      lresult = ::DefWindowProcW(m_pacmewindowingwindow, (::u32)pmessage->m_eusermessage.long_long(), pmessage->m_wparam, pmessage->m_lparam);

   //   }
   //   else
   //   {

   //      lresult = ::CallWindowProc(pfnWndProc, m_pacmewindowingwindow, (::u32)pmessage->m_eusermessage.long_long(), pmessage->m_wparam, pmessage->m_lparam);

   //   }

   //   pmessage->m_lresult = lresult;

   //}


   void window::set_icon(::windowing::icon *picon)
   {

      //auto estatus =

      ::windowing::window::set_icon(picon);

      //if (!estatus)
      //{

      //   //return estatus;

      //   throw ::exception(error_failed);

      //}

      if (::is_null(picon))
      {

         //return error_failed;

         throw ::exception(error_failed);

      }

      ::i32_size sizeSmall;

      //sizeSmall.cx = GetSystemMetrics(SM_CXSMICON);
      //sizeSmall.cy = GetSystemMetrics(SM_CYSMICON);
      sizeSmall.cx = 24;
      sizeSmall.cy = 24;

      HICON hiconSmall = (HICON)picon->get_os_data(sizeSmall);

      ::i32_size sizeBig;

      //sizeBig.cx = GetSystemMetrics(SM_CXICON);
      //sizeBig.cy = GetSystemMetrics(SM_CYICON);
      sizeBig.cx = 32;
      sizeBig.cy = 32;

      HICON hiconBig = (HICON)picon->get_os_data(sizeBig);

      HWND hwnd = ::as_HWND(this->operating_system_window());

      if (hiconSmall)
      {

         {
            //HWND hwnd = ::as_HWND(this->operating_system_window());
            user_interaction()->post_message((::user::enum_message)WM_SETICON, ICON_SMALL, (LPARAM)hiconSmall);
            //auto lasterror = ::windows::get_last_error();
            //information() << "ICON_BIT_SMALLER" << dwLastError;
         }

         ::SendMessage(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hiconSmall);

      }

      if (hiconBig)
      {

         //SetLastError(0);
         {
            // HWND hwnd = ::as_HWND(this->operating_system_window());
            //user_interaction()->post_message(WM_SETICON, ICON_BIG, (LPARAM)hiconBig);
            //::SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hicon);
            //auto lasterror = ::windows::get_last_error();

            //information() << "ICON_LARGER" << dwLastError;
         }
         ::SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hiconBig);

      }

      //return ::success;

   }


   //   void window::message_handler(::message::message * pmessage)
   //   {
   //
   //      if (::is_set(puserinteraction))
   //      {
   //
   //         puserinteraction->pre_translate_message(pmessage);
   //
   //      }
   //
   //      if (pmessage->m_bRet)
   //      {
   //
   //         return;
   //
   //      }
   //
   //      ::u32 message;
   //
   //      message = pmessage->m_eusermessage.umessage();
   //
   //      m_uiMessage = message;
   //
   //      m_wparam = pmessage->m_wparam;
   //
   //      m_lparam = pmessage->m_lparam;
   //
   //      if (message == WM_IME_SETCONTEXT)
   //      {
   //
   //         if (m_wparam == 1)
   //         {
   //
   //            m_lparam &= ~ISC_SHOWUICOMPOSITIONWINDOW;
   //
   //         }
   //
   //         pmessage->m_lresult = ::DefWindowProcW(m_pacmewindowingwindow, m_uiMessage, m_wparam, m_lparam);
   //
   //         pmessage->m_bRet = true;
   //
   //         return;
   //
   //      }
   //
   //      bool bUserElementalOk = !m_bDestroyImplOnly && puserinteraction && puserinteraction->m_bUserElementOk;
   //
   //      if (message == ::user::e_message_key_down ||
   //         message == ::user::e_message_key_up ||
   //         message == ::user::e_message_char ||
   //         message == ::user::e_message_sys_key_down ||
   //         message == ::user::e_message_sys_key_up ||
   //         message == ::user::e_message_sys_char ||
   //         message == WM_IME_KEYDOWN ||
   //         message == WM_IME_SETCONTEXT ||
   //         message == WM_IME_SELECT ||
   //         message == WM_IME_KEYUP ||
   //         message == WM_IME_CHAR ||
   //         message == WM_IME_STARTCOMPOSITION ||
   //         message == WM_IME_COMPOSITION ||
   //         message == WM_IME_COMPOSITIONFULL ||
   //         message == WM_IME_NOTIFY ||
   //         message == WM_IME_ENDCOMPOSITION)
   //      {
   //
   //         auto pkey = pmessage->m_pkey;
   //
   //         if (message == ::user::e_message_key_down)
   //         {
   //
   //            output_debug_string("\n Key Down Event ");
   //
   //         }
   //
   //
   //
   //         if (message == ::user::e_message_key_down || message == ::user::e_message_sys_key_down)
   //         {
   //            try
   //            {
   //               psession->set_key_pressed(pkey->m_ekey, true);
   //            }
   //            catch (...)
   //            {
   //            }
   //         }
   //         else if (message == ::user::e_message_key_up || message == ::user::e_message_sys_key_up)
   //         {
   //
   //            try
   //            {
   //
   //               psession->set_key_pressed(pkey->m_ekey, false);
   //
   //            }
   //            catch (...)
   //            {
   //
   //            }
   //
   //         }
   //
   //      }
   //
   //      if (message == ::user::e_message_timer)
   //      {
   //         //         puserinteraction->get_application()->step_timer();
   //      }
   //      else if (message == ::user::e_message_left_button_down)
   //      {
   //         ::i32_rectangle rectangleX;
   //         ::GetClientRect(::as_HWND(this->operating_system_window()), rectangleX);
   //         ::i32_rectangle rectangleWindow;
   //         ::GetWindowRect(::as_HWND(this->operating_system_window()), rectangleWindow);
   //         ::i32_rectangle rectangleRegion;
   //         HRGN hrgn = CreateRectRgn(0, 0, 0, 0);
   //         ::i32 regionType = ::GetWindowRgn(::as_HWND(this->operating_system_window()), hrgn);
   //         if (regionType != ERROR)
   //         {
   //            ::GetRgnBox(hrgn, rectangleRegion);
   //         }
   //         ::DeleteObject(hrgn); /* finished with region */
   //         WINDOWPLACEMENT wp;
   //         zero(wp);
   //         wp.length = sizeof(WINDOWPLACEMENT);
   //         ::GetWindowPlacement(::as_HWND(this->operating_system_window()), &wp);
   //         bool bZoomed = ::IsZoomed(::as_HWND(this->operating_system_window())) != false;
   //         bool bIconic = ::IsIconic(::as_HWND(this->operating_system_window())) != false;
   //      }
   //      else if (message == ::user::e_message_set_cursor
   //         || message == ::user::e_message_non_client_mouse_move)
   //      {
   //         //output_debug_string(".");
   //      }
   //      else
   //      {
   //
   //#ifdef _DEBUG
   //
   //         if (0)
   //         {
   //            switch (message)
   //            {
   //            case ::user::e_message_create:
   //               informationf("::user::e_message_create wparam=%08x lparam=%08x", pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            case ::user::e_message_window_position_changing:
   //               informationf("::user::e_message_window_position_changing wparam=%08x lparam=%08x", pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            case ::user::e_message_window_position_changed:
   //               informationf("::user::e_message_window_position_changed wparam=%08x lparam=%08x", pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            case ::user::e_message_activate:
   //               informationf("::user::e_message_activate wparam=%08x lparam=%08x", pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            case WM_ACTIVATEAPP:
   //               informationf("WM_ACTIVATEAPP wparam=%08x lparam=%08x", pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            case ::user::e_message_mouse_activate:
   //               informationf("::user::e_message_mouse_activate wparam=%08x lparam=%08x", pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            case ::user::e_message_non_client_activate:
   //               informationf("::user::e_message_non_client_activate wparam=%08x lparam=%08x", pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            case ::user::e_message_set_focus:
   //               informationf("::user::e_message_set_focus wparam=%08x lparam=%08x", pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            case ::user::e_message_kill_focus:
   //               informationf("::user::e_message_kill_focus wparam=%08x lparam=%08x", pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            case ::user::e_message_move:
   //               informationf("::user::e_message_move wparam=%08x lparam=%08x", pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            case ::user::e_message_size:
   //               informationf("::user::e_message_size wparam=%08x lparam=%08x", pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            default:
   //               informationf("MESSAGE %08x wparam=%08x lparam=%08x", message, pmessage->m_wparam, pmessage->m_lparam);
   //
   //               break;
   //            }
   //
   //         }
   //
   //#endif //__DEBUG
   //
   //      }
   //
   //      //
   //
   //
   //
   //      /*      else if(message == CA2M_BERGEDGE)
   //      {
   //      if(pmessage->m_wparam == BERGEDGE_GETAPP)
   //      {
   //      ::pointer<::aura::application> ppapp= (::pointer<::aura::application> pmessage->m_lparam;
   //      *ppapp = get_application();
   //      pmessage->m_bRet = true;
   //      return;
   //      }
   //      }*/
   //      //pmessage->set_lresult(0);
   //
   //      if (message == ::user::e_message_mouse_leave)
   //      {
   //
   //         auto papexsession = get_session();
   //
   //         ::aura::session * psession = nullptr;
   //
   //         if (papexsession)
   //         {
   //
   //            psession = papexsession;
   //
   //         }
   //
   //         if (psession && psession->m_puiCapture)
   //         {
   //
   //            psession->m_puiCapture->_000OnMouseLeave(pmessage);
   //
   //         }
   //         else if (puserinteraction)
   //         {
   //
   //            puserinteraction->_000OnMouseLeave(pmessage);
   //
   //         }
   //
   //         return;
   //
   //      }
   //
   //      if (message == ::user::e_message_left_button_down ||
   //         message == ::user::e_message_left_button_up ||
   //         message == ::user::e_message_middle_button_down ||
   //         message == ::user::e_message_middle_button_up ||
   //         message == ::user::e_message_right_button_down ||
   //         message == ::user::e_message_right_button_up ||
   //         message == ::user::e_message_left_button_double_click ||
   //         message == ::user::e_message_mouse_move ||
   //         message == ::user::e_message_non_client_mouse_move ||
   //         message == ::user::e_message_mouse_wheel)
   //      {
   //
   //         message::mouse * pmouse = dynamic_cast <::message::mouse *> (pmessage);
   //
   //         if (message >= WM_MOUSEFIRST
   //            && message <= WM_MOUSELAST
   //            && m_bTranslateMouseMessageCursor
   //            && !pmouse->m_bTranslated)
   //         {
   //
   //            pmouse->m_bTranslated = true;
   //
   //            ::ClientToScreen(::as_HWND(this->operating_system_window()), &pmouse->m_point);
   //
   //         }
   //
   //         if (message == ::user::e_message_left_button_down)
   //         {
   //
   //            informationf("::user::e_message_left_button_down");
   //
   //            string strType = ::str().demangle(puserinteraction->type_name());
   //
   //            if (strType.case_insensitive_contains("list_box"))
   //            {
   //
   //               ::output_debug_string("list_box ::user::e_message_left_button_down");
   //
   //            }
   //
   //         }
   //         else if (message == ::user::e_message_left_button_up)
   //         {
   //
   //            informationf("::user::e_message_left_button_up");
   //
   //         }
   //         else if (message == ::user::e_message_non_client_left_button_up)
   //         {
   //
   //            informationf("::user::e_message_non_client_left_button_up");
   //
   //         }
   //         else if (message == ::user::e_message_non_client_left_button_down)
   //         {
   //
   //            informationf("::user::e_message_non_client_left_button_down");
   //
   //            string strType;
   //
   //            if (strType.case_insensitive_contains("list_box"))
   //            {
   //
   //               ::output_debug_string("list_box ::user::e_message_non_client_left_button_down");
   //
   //            }
   //
   //         }
   //
   //         auto papexsession = get_session();
   //
   //         ::aura::session * psession = nullptr;
   //
   //         if (papexsession)
   //         {
   //
   //            psession = papexsession;
   //
   //         }
   //
   //         if (psession)
   //         {
   //
   //            psession->on_ui_mouse_message(pmouse);
   //
   //         }
   //
   //         if (message == ::user::e_message_mouse_move)
   //         {
   //            // We are at the message handler procedure.
   //            // mouse messages originated from message handler and that are mouse move happenings should end up with the correct cursor.
   //            // So the procedure starts by setting to the default cursor,
   //            // what forces, at the end of message processing, setting the bergedge cursor to the default cursor, if no other
   //            // handler has set it to another one.
   //            pmouse->m_ecursor = cursor_default;
   //
   //            //information() << "windows::user::e_message_mouse_move(%d,%d)", pmouse->m_point.x, pmouse->m_point.y;
   //
   //            string strType;
   //
   //            if (puserinteraction)
   //            {
   //
   //               strType = ::str().demangle(puserinteraction->type_name());
   //
   //               if (strType.case_insensitive_contains("list_box"))
   //               {
   //
   //                  //::output_debug_string("list_box ::user::e_message_mouse_move");
   //
   //               }
   //
   //            }
   //
   //         }
   //         else if (message == ::user::e_message_non_client_mouse_move)
   //         {
   //            // We are at the message handler procedure.
   //            // mouse messages originated from message handler and that are mouse move happenings should end up with the correct cursor.
   //            // So the procedure starts by setting to the default cursor,
   //            // what forces, at the end of message processing, setting the bergedge cursor to the default cursor, if no other
   //            // handler has set it to another one.
   //            pmouse->m_ecursor = cursor_default;
   //         }
   //
   //         if (psession)
   //         {
   //
   //            auto puiCapture = psession->m_puiCapture;
   //
   //            if (::is_set(puiCapture))
   //            {
   //
   //               puiCapture->_000OnMouse(pmouse);
   //
   //               return;
   //
   //            }
   //
   //         }
   //
   //         _008OnMouse(pmouse);
   //
   //         return;
   //
   //      }
   //
   //      if (message == MESSAGE_OLE_DRAGENTER ||
   //         message == MESSAGE_OLE_DRAGOVER ||
   //         message == MESSAGE_OLE_DRAGLEAVE ||
   //         message == MESSAGE_OLE_DRAGDROP)
   //      {
   //
   //         message::drag_and_drop * pdrag = (::message::drag_and_drop *)pmessage;
   //
   //         auto puserinteraction = pdrag->userinteraction();
   //
   //         //hwnd_array hwnda;
   //         //user::interaction_pointer_array wnda;
   //         //wnda = *psystem->m_puiptraFrame;
   //         //hwnda = wnda.get_hwnda();
   //         //user::window_util::SortByZOrder(hwnda);
   //         //for (::i32 i = 0; i < hwnda.get_size(); i++)
   //         //{
   //         //   ::pointer<::user::interaction>puserinteraction = wnda.find_first(hwnda[i]);
   //         //   if (puserinteraction != nullptr)
   //         //   {
   //
   //         if (puserinteraction)
   //         {
   //            puserinteraction->_000OnDrag(pdrag);
   //            if (pdrag->m_bRet)
   //               return;
   //
   //         }
   //         /*        }
   //              }*/
   //         return;
   //      }
   //      if (message == ::user::e_message_key_down ||
   //         message == ::user::e_message_key_up ||
   //         message == ::user::e_message_char ||
   //         message == ::user::e_message_sys_key_down ||
   //         message == ::user::e_message_sys_key_up ||
   //         message == ::user::e_message_sys_char ||
   //         message == WM_IME_KEYDOWN ||
   //         message == WM_IME_KEYUP ||
   //         message == WM_IME_CHAR ||
   //         message == WM_IME_SELECT ||
   //         message == WM_IME_SETCONTEXT ||
   //         message == WM_IME_STARTCOMPOSITION ||
   //         message == WM_IME_COMPOSITION ||
   //         message == WM_IME_COMPOSITIONFULL ||
   //         message == WM_IME_NOTIFY ||
   //         message == WM_IME_ENDCOMPOSITION ||
   //         message == WM_INPUTLANGCHANGE)
   //      {
   //
   //
   //         message::key * pkey = (::message::key *)pmessage;
   //
   //         ::pointer<::user::interaction>puiFocus;
   //
   //         auto papexsession = get_session();
   //
   //         ::aura::session * psession = nullptr;
   //
   //         if (papexsession)
   //         {
   //
   //            psession = papexsession;
   //
   //         }
   //
   //         if (psession)
   //         {
   //
   //            puiFocus = puserinteraction->get_keyboard_focus();
   //
   //         }
   //
   //         if (puiFocus && puiFocus->IsWindow() && puiFocus != puserinteraction)
   //         {
   //
   //            puiFocus->send(pkey);
   //
   //            if (pmessage->m_bRet)
   //            {
   //
   //               return;
   //
   //            }
   //
   //         }
   //         else if (!pkey->m_bRet)
   //         {
   //
   //            if (puserinteraction != nullptr)
   //            {
   //
   //               puserinteraction->_000OnKey(pkey);
   //
   //               if (pmessage->m_bRet)
   //               {
   //
   //                  return;
   //
   //               }
   //
   //            }
   //
   //         }
   //
   //         //m_wparam-
   //
   //         //m_lparam = pmessage->m_lparam;
   //
   //         //pmessage->set_lresult(::default_window_procedure(message, pmessage->m_wparam, pmessage->m_lparam));
   //
   //         //return;
   //
   //      }
   //
   //      if (message == ::user::e_message_event)
   //      {
   //
   //         puserinteraction->handle_event(pmessage);
   //
   //         return;
   //
   //      }
   //
   //      ::user::window::message_handler(pmessage);
   //
   //      //if(pmessage->m_bRet && !pmessage->m_bDoSystemDefault)
   //
   //      if (pmessage->m_bRet)
   //      {
   //
   //         return;
   //
   //      }
   //
   //      if (message == WM_IME_STARTCOMPOSITION ||
   //         message == WM_IME_COMPOSITION ||
   //         message == WM_IME_COMPOSITIONFULL ||
   //         message == WM_IME_NOTIFY ||
   //         message == WM_IME_ENDCOMPOSITION ||
   //         message == WM_IME_SELECT ||
   //         message == WM_IME_SETCONTEXT)
   //      {
   //
   //         //return;
   //
   //      }
   //
   //      //if (bUserElementalOk && pmessage->m_bWindowProc)
   //      //{
   //      //
   //      //   if (puserinteraction != nullptr)
   //      //   {
   //      //
   //      //      puserinteraction->default_window_procedure(pmessage);
   //
   //      //   }
   //      //   else
   //      //   {
   //      //
   //      //      pmessage->set_lresult(::DefWindowProcW(m_pacmewindowingwindow, pmessage->m_eusermessage, pmessage->m_wparam, pmessage->m_lparam));
   //
   //      //   }
   //
   //      //}
   //
   //   }


   bool window::window_rectangle(::i32_rectangle *prectangle)
   {

      RECT rectangle;

      if (!::GetWindowRect(::as_HWND(this->operating_system_window()), &rectangle))
      {

         return false;

      }

      *prectangle = rectangle;

      return true;

   }


   WNDPROC *window::GetSuperWndProcAddr()
   {

      // Note: it is no longer necessary to override GetSuperWndProcAddr
      //  for each control class with a different WNDCLASS.
      //  This implementation now uses instance data, such that the previous
      //  WNDPROC can be anything.

      return &m_pfnSuper;

   }


   bool window::rectangle(::i32_rectangle *prectangle)
   {

      RECT rectangle;

      if (!::GetClientRect(::as_HWND(this->operating_system_window()), &rectangle))
      {

         return false;

      }

      *prectangle = rectangle;

      return true;

   }


   void window::non_top_most_upper_window_rects(::i32_rectangle_array_base &recta)
   {

      /// from top to bottom
      ::windows::top_level_enum toplevelenum;

      auto phwnda = toplevelenum.m_phwnda;

      HWND hwnd = ::as_HWND(this->operating_system_window());

      ::collection::index iFind = phwnda->find_first(hwnd);

      if (iFind < 0)
      {

         return;

      }

      ::i32_rectangle rHigher;

      for (iFind--; iFind >= 0; iFind--)
      {

         hwnd = phwnda->element_at(iFind);

         ::i32 iExStyle = GetWindowLong(hwnd, GWL_EXSTYLE);

         if ((iExStyle & WS_EX_TOPMOST) == WS_EX_TOPMOST)
         {

            continue;

         }

         if (::GetWindowRect(hwnd, (RECT *)&rHigher))
         {

            recta.add(rHigher);

         }

      }

   }


   void window::set_finish()
   {

      informationf(
         "ShutdownDiagnostic windowing_win32::window::set_finish hwnd=%p thread=%lu",
         ::as_HWND(operating_system_window()),
         (unsigned long)::GetCurrentThreadId());

      //auto estatus =

      ::windowing::window::set_finish();

      //return estatus;

   }


   void window::set_tool_window(bool bSet)
   {

      if (bSet)
      {

         _modify_ex_style(0, WS_EX_TOOLWINDOW, SWP_FRAMECHANGED);

      }
      else
      {

         _modify_ex_style(WS_EX_TOOLWINDOW, 0, SWP_FRAMECHANGED);

      }

      //return ::success;

   }


   bool window::is_tool_window()
   {

      return _get_ex_style() & WS_EX_TOOLWINDOW;

   }


   void window::_task_transparent_mouse_event()
   {

      informationf("start window::_task_transparent_mouse_event");

      auto ptask = ::get_task();

      ::i32_point pointCursor;

      ::i32_point pointMouseMove;

      //auto pimpl = m_pwindow;

      auto pwindowing = windowing();

      auto itask = user_interaction()->user_thread()->m_itask;

      HWND hwnd = ::as_HWND(this->operating_system_window());

      lparam lparam;

      ::i32_rectangle rectangleX;

      while (ptask->should_run())
      {

         if (m_timeLastMouseMove.elapsed() < 20_ms)
         {

            ::preempt(30_ms);

            continue;

         }

         auto hwndCapture = windows::get_mouse_capture(itask);

         if (hwndCapture != nullptr)
         {

            //output_debug_string("a mouse capture");

         }

         if (hwndCapture == hwnd)
         {

            ::preempt(50_ms);

            continue;

         }

         ::GetCursorPos((POINT *)&pointCursor);

         pointMouseMove = pointCursor;

         ::ScreenToClient(hwnd, (POINT *)&pointMouseMove);

         if (m_pointMouseMove == pointMouseMove)
         {

            ::preempt(30_ms);

            continue;

         }

         ::GetClientRect(hwnd, (RECT *)&rectangleX);

         if (!rectangleX.contains(pointMouseMove))
         {

            if (m_bTrackMouseLeave)
            {

               user_interaction()->post_message(::user::e_message_mouse_leave);

            }

            ::preempt(100_ms);

            continue;

         }

         lparam = MAKELPARAM(pointMouseMove.x, pointMouseMove.y);

         m_timeLastMouseMove.Now();

         //user_interaction()->post_message(::user::e_message_mouse_move, 0, lparam);

         user_interaction()->send_message(::user::e_message_mouse_move, 0, lparam);

         //::SendMessage(hwnd, ::user::e_message_mouse_move, 0, lparam);

         ::preempt(5_ms);

      }

      informationf("end window::_task_transparent_mouse_event");

   }


   ::i32_boolean window::is_composite()
   {
#if defined(__REACTOS__)
      // Keep opaque presentation on ReactOS, but allow the same binary to use
      // native composition when running on genuine Windows.
      static const bool runningOnReactOS = node()->get_current_operating_system_name() == "ReactOS";
      if (runningOnReactOS)
      {
         return false;
      }
#endif
      auto pinteraction = user_interaction();
      return pinteraction && pinteraction->m_bCompositedFrameWindow;
   }


   void window::on_message_paint(::message::message *pmessage)
   {
#if defined(__REACTOS__)
      if (!is_composite() && !platform_application()->use_gpu_swap_chain())
      {
         PAINTSTRUCT paint{};
         ::BeginPaint(::as_HWND(operating_system_window()), &paint);
         ::EndPaint(::as_HWND(operating_system_window()), &paint);
         pmessage->m_bRet = true;
         pmessage->m_lresult = 0;
         // Request a fresh frame without taking a rendering lock on the UI thread.
         if (auto pinteraction = user_interaction())
         {
            pinteraction->set_need_redraw();
            pinteraction->post_redraw();
         }
         return;
      }
#endif


      //PAINTSTRUCT ps;
      //HDC hdc = BeginPaint(m_hwnd, &ps);
      //RECT rc{100, 100, 200, 200};
      //auto hbr = ::CreateSolidBrush(RGB(100, 160, 220));
      //FillRect(hdc, &rc, hbr);
      //::GetWindowRect(m_hwnd, &rc);
      //::DeleteObject(hbr);
      ////display();                                              // OpenGL -> DIB
      ////BitBlt(hdc, 0, 0, width(rc), height(rc), m_hdcProto, 0, 0, SRCCOPY); // DIB -> hDC// можно и так://

      ////BITMAPINFOHEADER BIH;            // и заголовок// …// создаем DIB section// создаем структуру BITMAPINFOHEADER, описывающую наш DIBint iSize = sizeof(BITMAPINFOHEADER);  // размер
      ////memset(&BIH, 0, iSize);

      ////BIH.biSize = iSize;        // размер структуры
      ////BIH.biWidth = cxDIB;       // геометрия
      ////BIH.biHeight = cyDIB;      // битмапа
      ////BIH.biPlanes = 1;          // один план
      ////BIH.biBitCount = 24;       // 24 bits per pixel
      ////BIH.biCompression = BI_RGB;// без сжатия// создаем новый DC в памяти
      //BITMAPINFO bmp_info;
      //memset(&bmp_info, 0x0, sizeof(bmp_info));
      //bmp_info.bmiHeader=m_bitmapinfoheaderProto;
      //SetDIBitsToDevice(hdc, 0, 0, width(rc), height(rc),
      //   0, 0, 0, height(rc), &m_pbitsProto, &bmp_info, DIB_RGB_COLORS);
      //EndPaint(m_hwnd, &ps);

   }


   void window::on_message_destroy(::message::message *pmessage)
   {

      __UNREFERENCED_PARAMETER(pmessage);

   }


   void window::on_message_non_client_destroy(::message::message *pmessage)
   {

      __UNREFERENCED_PARAMETER(pmessage);

      //destroy();

   }


   void window::_001OnCreate(::message::message *pmessage)
   {

      ::pointer<::message::create> pcreate(pmessage);


      {

         /*          DEVMODE dm;

                  if (EnumDisplaySettings(nullptr, ENUM_CURRENT_SETTINGS, &dm))
                  {

                     set_config_per_second(dm.dmDisplayFrequency);

                  }*/

      }

      //         default_message_handler(pmessage);

      auto puserinteraction = user_interaction();

      if (puserinteraction)
      {

         if (puserinteraction->is_message_only_window() || puserinteraction->cast<
                ::windowing_win32::system_interaction>())
         {

            informationf("good : opt out!");

         }

         if (user_interaction()->m_bUserElementOk)
         {

            pcreate->m_lresult = 0;

         }

      }

   }


   ::f32 window::get_density_dpi_for_window()
   {

      auto hwnd = ::as_HWND(this->operating_system_window());

      auto operatingsystemwindow = ::as_operating_system_window(hwnd);

      return (::f32)::get_dpi_for_window(operatingsystemwindow);

   }


   ::f32 window::get_density_base_dpi_for_window()
   {
      
      return 96.f;

   }


   //::f32 window::point_dpi(::f32 points)
   //{

   //   ::f32 fDpi = get_dpi_for_window();

   //   return points * fDpi / 72.f;

   //}


   //::f32 window::dpiy(::f32 y)
   //{

   //   ::f32 fDpi = get_dpi_for_window();

   //   return y * fDpi / 96.f;

   //}


   //::f32 window::dpix(::f32 x)
   //{

   //   ::f32 fDpi = get_dpi_for_window();

   //   return x * fDpi / 96.f;

   //}


   //::f32 window::y_dpi(::f32 y)
   //{

   //   ::f32 fDpi = get_dpi_for_window();

   //   return y / fDpi;

   //}


   //::f32 window::x_dpi(::f32 x)
   //{

   //   ::f32 fDpi = get_dpi_for_window();

   //   return x / fDpi;

   //}


   //void window::_window_request_presentation_locked()
   //{

   //   auto puserinteraction = user_interaction();

   //   puserinteraction->_window_request_presentation_unlocked();

   //   //auto pprodevian = m_pprodevian;

   //   //puserinteraction->interaction_post(pprodevian->m_procedureWindowShow);

   //}


   void window::__update_graphics_buffer()
   {

      m_pgraphicsgraphics->update_screen();

      /*auto puserinteraction = user_interaction();

      if (!puserinteraction)
      {

         return;

      }

      auto pprodevian = m_pprodevian;

      if (!pprodevian)
      {

         return;

      }

      if(m_bUpdateScreenSynchronously)
      {

         pprodevian->m_procedureUpdateScreen();

      }
      else
      {

         pprodevian->post_procedure(pprodevian->m_procedureUpdateScreen);

      }*/

   }


   void window::post_redraw(bool bAscendants)
   {

      ::windowing::window::post_redraw(bAscendants);

   }


   void window::on_redraw_window(::u32 flags)
   {

      if (!(_get_ex_style() & WS_EX_LAYERED))
      {

         ::RedrawWindow(::as_HWND(this->operating_system_window()), nullptr, nullptr, flags);

      }

   }


   //   defer_co_initialize_ex(false);

   //   comptr < ITaskbarList>                     tasklist;

   //   HRESULT hr = tasklist.CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER);

   //   if (SUCCEEDED(hr) && SUCCEEDED(hr = tasklist->HrInit()))
   //   {

   //      if (bShow)
   //      {

   //         hr = tasklist->AddTab((HWND)get_oswindow());

   //         informationf("result = %d", hr);

   //      }
   //      else
   //      {

   //         tasklist->DeleteTab((HWND)get_oswindow());

   //      }

   //   }

   //}


   //void window::get_cursor_position(::i32_point * ppointCursor)
   //{

   //   ::GetCursorPos((POINT *)&m_pointCursor);

   //   *ppointCursor = m_pointCursor;

   //}


   //void window::set_cursor_position(const ::i32_point & pointCursor)
   //{

   //   ::SetCursorPos(pointCursor.x, pointCursor.y);

   //}


   void window::defer_show_system_menu(::user::mouse *pmouse)
   {

      //::pointer < ::windows::micro::user >pnanouserWindows = system()->acme_windowing();

      //auto hwnd = m_hwnd;

      //pnanouserWindows->_defer_show_system_menu(hwnd, &m_hmenuSystem, pointAbsolute);

      _defer_show_system_menu(pmouse);

   }


   bool window::on_window_procedure(::lresult &lresult, ::u32 message, ::wparam wparam, ::lparam lparam)
   {

      if (message == WM_PAINT)
      {

         if (platform_application()->use_gpu_swap_chain())
         {

            auto hwnd = ::as_HWND(this->operating_system_window());

            lresult = ::DefWindowProc(hwnd, message, wparam, lparam);

            return true;

         }

      }
      else if (message == WM_ERASEBKGND)
      {

         lresult = 0;

         return true;

      }

      auto pwin32windowing = win32_windowing();

      auto emessageTaskbarCreated = pwin32windowing->m_emessageWindowsTaskbarCreatedMessage;

      if (message == emessageTaskbarCreated)
      {

         output_debug_string("TaskbarCreateMessage");

      }

      if (message == WM_USER + 1297)
      {

         ::procedure procedure(lparam);

         procedure();

         lresult = 0;

         return true;

      }

      if (message == WM_USER + 123)
      {

         output_debug_string("let's see");

      }

      lresult = 0;

      //if (hwnd == m_hwnd && on_window_procedure(lresult, message, wparam, lparam))
      //{

      //   return lresult;

      //}

      //if (message == WM_WINDOWPOSCHANGED)
      //{

      //   //if (m_bSizeMoveMode)
      //   {

      //      auto pwindowpos = (WINDOWPOS *)lparam;

      //      //::GetWindowRect(m_hwnd, &r);

      //      auto pointLparam = lparam_as_point(lparam);

      //      //auto xPos = (::i32)(::i16)LOWORD(lparam);   // horizontal position
      //      //auto yPos = (::i32)(::i16)HIWORD(lparam);   // vertical position
      //      auto xPos = pwindowpos->x;
      //      auto yPos = pwindowpos->y;

      //      //::i32_point p(r.left, r.top);

      //      ::i32_point p(xPos, yPos);

      //      m_pointWindow = p;

      //      //::SetWindowPos(m_hwnd, nullptr, xPos, yPos, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

      //      user_interaction()->layout().m_statea[::user::e_layout_sketch].m_point2 = p;
      //      user_interaction()->layout().m_statea[::user::e_layout_lading].m_point2 = p;
      //      user_interaction()->layout().m_statea[::user::e_layout_layout].m_point2 = p;
      //      user_interaction()->layout().m_statea[::user::e_layout_design].m_point2 = p;
      //      user_interaction()->layout().m_statea[::user::e_layout_output].m_point2 = p;
      //      user_interaction()->layout().m_statea[::user::e_layout_window].m_point2 = p;
      //      user_interaction()->layout().m_statea[::user::e_layout_normal].m_point2 = p;

      //      ::pointer < buffer > pbuffer  = m_pgraphicsgraphics;

      //      {

      //         auto pitem = pbuffer->get_buffer_item();

      //         if (pitem)
      //         {

      //            pitem->m_point = p;

      //         }

      //      }

      //      {

      //         auto pitem = pbuffer->get_screen_item();

      //         if (pitem)
      //         {

      //            pitem->m_point = p;

      //         }

      //      }

      //      return 0;

      //   }

      //}

      if (message == ::user::e_message_create)
      {

         informationf("::user::e_message_create");

      }
      else if (message == WM_SYSCOMMAND)
      {

         informationf("WM_SYSCOMMAND");

      }
      else if (message == WM_CHAR)
      {

         informationf("WM_CHAR");

      }
      else if (message == WM_KEYDOWN)
      {

         informationf("WM_KEYDOWN");

      }
      else if (message == WM_SYSKEYDOWN)
      {

         informationf("WM_SYSKEYDOWN");

      }
      else if (message == WM_SYSKEYUP)
      {

         informationf("WM_SYSKEYUP");

      }
      else if (message == ::user::e_message_show_window)
      {

         informationf("::user::e_message_show_window");

      }
      else if (message == ::user::e_message_left_button_double_click)
      {

         information() << "::user::e_message_left_button_double_click";

      }
      else if (message == ::user::e_message_activate)
      {

         if (wparam > 0)
         {

            auto hwnd = ::as_HWND(this->operating_system_window());

            information() << "activation window " << (iptr)hwnd;

            information() << "GetCapture " << (iptr)::GetCapture();

         }
         else
         {

            auto hwnd = ::as_HWND(this->operating_system_window());

            information() << "(2) activation window " << (iptr)hwnd;

            information() << "(2) GetCapture " << (iptr)::GetCapture();

         }

         information() << "::user::e_message_activate wparam : " << wparam.m_wparam;

      }

      //if (is_registered_windows_message(message))
      //{

      //   lresult = ::DefWindowProcW(m_hwnd, message, wparam, lparam);

      //   return lresult;

      //}

      //auto pimpl = m_pwindow;

      //if (pimpl)
      {

         auto hwnd = ::as_HWND(this->operating_system_window());

         if (__windows_message_bypass(hwnd, message, wparam, (iptr)lparam, lresult))
         {

            return lresult;

         }

      }

      if (message == WM_SYSCOMMAND)
      {

         if (wparam == SC_KEYMENU)
         {
            //}
            //if (message == WM_KEYDOWN || message == WM_SYSKEYDOWN)
            //{

            //   if (wparam == VK_SPACE)
            //   {

            //      if (0x8000 & GetAsyncKeyState(VK_RMENU)
            //         || 0x8000 & GetAsyncKeyState(VK_LMENU))
            //      {

            RECT r;

            auto hwnd = ::as_HWND(this->operating_system_window());

            GetWindowRect(hwnd, &r);

            auto pmouse = create_newø<::message::mouse>();

            pmouse->m_pointAbsolute.x = r.left;
            pmouse->m_pointAbsolute.y = r.top;

            defer_show_system_menu(pmouse);

            return 0;

            //}

         }

      }

      //if (message == WM_INITMENU)
      //{

      //   ::pointer < ::windows::micro::user > pnanouser = system()->acme_windowing();

      //   LRESULT lresult = 0;

      //   if (pnanouser->_on_default_system_menu_init_menu(lresult, m_hwnd, m_hmenuSystem, wparam))
      //   {

      //      return lresult;

      //   }

      //}

      //return ::DefWindowProcW(hwnd, message, wparam, lparam);

      //auto psystem = system();

      //if (pimpl)
      {

         m_uiMessage = message;

         m_wparam = wparam;

         m_lparam = lparam;

         auto puserinteraction = user_interaction();

         if (message == ::user::e_message_activate)
         {

            if (puserinteraction)
            {

               puserinteraction->informationf("__window_procedure ::user::e_message_activate");

            }

         }
         else if (message == ::user::e_message_create)
         {

            if (puserinteraction)
            {

               puserinteraction->informationf("::user::e_message_create");

            }

         }

         if (message == ::user::e_message_left_button_down)
         {

            if (puserinteraction)
            {

               puserinteraction->informationf("::user::e_message_left_button_down");

            }

         }
         else if (message == ::user::e_message_left_button_up)
         {

            if (puserinteraction)
            {

               puserinteraction->informationf("::user::e_message_left_button_up");

            }

         }
         else if (message == ::user::e_message_right_button_up)
         {

         }
         else if (message == 33815)
         {

            if (puserinteraction)
            {

               string strType = ::platform::type(puserinteraction).name();

               if (strType.contains("list_box"))
               {

                  puserinteraction->informationf("list_box");
               }

            }

         }

         if (message == ::user::e_message_mouse_move)
         {

            if (lparam.m_lparam == m_lparamLastMouseMove.m_lparam)
            {

               return 0;

            }

            m_lparamLastMouseMove = lparam;

            auto pointMouseMove = lparam.point();

            if (m_pointMouseMove == pointMouseMove)
            {

               return 0;

            }

            m_pointMouseMove = pointMouseMove;

            //if (m_pointMouseMove == pointMouseMove)
            //{

            //   return 0;

            //}

            m_pointMouseMove = pointMouseMove;

            m_timeLastMouseMove.Now();

         }
         else if (message == ::user::e_message_timer)
         {

            //if (wparam == e_timer_transparent_mouse_event)
            //{

            //   if (m_pointMouseMove == pointMouseMove)
            //   {

            //      return 0;

            //   }

            //   m_pointCursor = pointCursor;

            //   lparam = MAKELPARAM(pointCursor.x, pointCursor.y);

            //   call_message_handler(::user::e_message_mouse_move, 0, lparam);

            //}
            //else
            //{

            //   // ignoring Timer Event

            //   output_debug_string("iTE\n");

            //}

            return 0;

         }

         if (m_bDestroyImplOnly &&  ::is_set(puserinteraction))
         {

            auto pmessage = get_message((::user::enum_message)message, wparam, (iptr)lparam);

            try
            {

               message_handler(pmessage);

            }
            catch (...)
            {

            }

            if (!pmessage->m_bRet)
            {

               default_message_handler(pmessage);

            }

            lresult = pmessage->m_lresult;

         }
         else if (::is_set(puserinteraction))
         {

            if (message == WM_GETTEXT)
            {

               auto hwnd = ::as_HWND(this->operating_system_window());

               return ::DefWindowProcW(hwnd, message, wparam, lparam);

            }
            else if (message == WM_GETTEXTLENGTH)
            {

               auto hwnd = ::as_HWND(this->operating_system_window());

               return ::DefWindowProcW(hwnd, message, wparam, lparam);

            }
            else if (message == WM_SETTEXT)
            {

               auto hwnd = ::as_HWND(this->operating_system_window());

               return ::DefWindowProcW(hwnd, message, wparam, lparam);

            }
            if (message == 34831)
            {

               //output_debug_string("message34381");
            }

            auto pmessage = get_message((::user::enum_message)message, wparam, (iptr)lparam);

            try
            {

               if (message == WM_LBUTTONDOWN
                   || message == WM_LBUTTONUP
                   || message == WM_RBUTTONDOWN
                   || message == WM_RBUTTONUP
                   || message == WM_MBUTTONDOWN
                   || message == WM_MBUTTONUP)
               {

                  pmessage->m_actioncontext.m_puseractivationtoken =
                     allocateø::win32::acme::windowing::activation_token(::get_task());

               }

               puserinteraction->message_handler(pmessage);
               //message_handler(pmessage);

            }
            catch (::exception &e)
            {

               get_task()->handle_exception(e);

               ::pointer<::exception> pexception = e.clone();

               if (pexception)
               {

                  ::string str;

                  str.formatf("Exception while handling message %d", message);

                  pexception->m_strMessage += ", " + str;

                  m_exceptiona.add(pexception);

               }

               if (message == WM_CREATE)
               {

                  lresult = -1;

                  return true;

               }

            }
            catch (...)
            {

               ::string str;

               str.formatf("Exception while handling message %d", message);

               m_exceptiona.add(allocateø::exception(error_catch_all_exception, str));

               if (message == WM_CREATE)
               {

                  lresult = -1;

                  return true;

               }

            }

            if (!pmessage->m_bRet)
            {

               pmessage->m_bRet = ::win32::acme::windowing::window::on_window_procedure(
                  pmessage->m_lresult, 
                  pmessage->m_eusermessage, 
                  pmessage->m_wparam, 
                  pmessage->m_lparam);

            }

            if (!pmessage->m_bRet)
            {

               puserinteraction->default_message_handler(pmessage);

            }

            lresult = pmessage->m_lresult;

         }
         else
         {

            return ::win32::acme::windowing::window::on_window_procedure(lresult, message, wparam, lparam);

            //auto hwnd = ::as_HWND(this->operating_system_window());

//            lresult = ::DefWindowProcW(hwnd, message, wparam, lparam);

         }

      }

      return true;

   }


   void window::on_message_window_position_changed(::message::message *pmessage)
   {

      auto pwindowpos = (WINDOWPOS *)(void *)pmessage->m_lparam.m_lparam;

      if (pwindowpos)
      {

         // Activation/z-order notifications carry no geometry change. For
         // layered windows the new size is committed by UpdateLayeredWindow;
         // querying the HWND here can still return the previous frame's size
         // and overwrite a pending fullscreen layout.
         if ((pwindowpos->flags & (SWP_NOMOVE | SWP_NOSIZE)) == (SWP_NOMOVE | SWP_NOSIZE))
         {

            return;

         }


         // WINDOWPOS coordinates whose SWP_NOMOVE/SWP_NOSIZE bits are set are
         // not geometry. In particular, the layered-window presentation path
         // uses SetWindowPos only for z-order/activation and passes those bits.
         // Reading x/y/cx/cy unconditionally can therefore publish a rectangle
         // that the HWND never had. Query the complete post-operation rectangle
         // and publish its position and size as one synchronized pair.
         RECT rectangleNative{};

         ::i32_rectangle rectangleWindow;

         if (::GetWindowRect(::as_HWND(this->operating_system_window()), &rectangleNative))
         {

            rectangleWindow = rectangleNative;

         }
         else
         {

            rectangleWindow = {m_pointWindow, m_sizeWindow};

            if (!(pwindowpos->flags & SWP_NOMOVE))
            {

               rectangleWindow.move_to({pwindowpos->x, pwindowpos->y});

            }

            if (!(pwindowpos->flags & SWP_NOSIZE))
            {

               rectangleWindow.set_size({pwindowpos->cx, pwindowpos->cy});

            }

         }

         if (m_pmutexBufferSizeAndPosition)
         {

            synchronous_lock synchronouslockBufferSizeAndPosition(
               m_pmutexBufferSizeAndPosition, DEFAULT_SYNCHRONOUS_LOCK_SUFFIX);

            m_pointWindow = rectangleWindow.origin();
            m_sizeWindow = rectangleWindow.size();

         }
         else
         {

            m_pointWindow = rectangleWindow.origin();
            m_sizeWindow = rectangleWindow.size();

         }

         auto puserinteraction = user_interaction();

         if (puserinteraction)
         {

            puserinteraction->_on_configure_notify_unlocked(rectangleWindow);

         }

      }

   }


   void window::set_opacity(::f64 dOpacity)
   {

      m_uOpacity = (::u8)(minimum_maximum(dOpacity, 0., 1.) * 255.0);

   }


   void window::user_send(const ::procedure &procedure)
   {

      //if (m_hwnd)
      //{

      //   ::SendMessage(m_hwnd, WM_USER + 1297, 0, (lparam)(::uptr)(::subparticle *)procedure.m_pbase.m_p);

      //}
      //else
      if (m_puserthread)
      {

         m_puserthread->send(procedure);

      }
      else
      {

         ::win32::acme::windowing::window::user_send(procedure);

      }

   }


   void window::user_post(const ::procedure &procedure)
   {

      auto puserinteraction = user_interaction();

      if (!puserinteraction)
      {

         ::windowing::window::user_post(procedure);

         return;

      }

      user_interaction()->user_post(procedure);

   }


   void window::main_send(const ::procedure &procedure)
   {

      user_send(procedure);

   }


   void window::main_post(const ::procedure &procedure)
   {

      user_post(procedure);

   }


   void window::_raw_client_to_screen(::i32_point &point)
   {

      ::ClientToScreen(::as_HWND(this->operating_system_window()), (POINT *)&point);

   }


   void window::_raw_screen_to_client(::i32_point &point)
   {

      ::ScreenToClient(::as_HWND(this->operating_system_window()), (POINT *)&point);

   }


} // namespace windowing_win32
