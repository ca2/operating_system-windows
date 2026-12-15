// Created by camilo on 2021-01-30 <3ThomasBS_!!
#include "platform.h"
#undef USUAL_OPERATING_SYSTEM_SUPPRESSIONS
//#include "mouse_hook.h"
//#include "keyboard_hook.h"
#include "cursor.h"
#include "windowing.h"
#include "window.h"
#include "keyboard.h"
#include "display.h"
#include "message_window.h"
#include "monitor.h"
#include "system_interaction.h"
//#include "top_level_enum.h"
#include "win32.h"
//#include "window_util.h"
#include "acme/constant/user_message.h"
#include "acme/constant/user_key.h"
#include "acme/exception/exception.h"
#include "apex/platform/system.h"
#include "aura/message/user.h"
#include "aura/graphics/draw2d/draw2d.h"
#include "aura/platform/session.h"
#include "aura/platform/application.h"
#include "aura/user/user/interaction_array.h"
#include "aura/windowing/cursor.h"
#include "acme/operating_system/windows/top_level_enum.h"
#include "acme/operating_system/windows/windows.h"

wparam MapLeftRightKeys(wparam vk, lparam lParam);


namespace windowing_win32
{


   windowing::windowing()
   {

      //m_pWindowing4 = this;

      //      set_layer(LAYERED_IMPL, this);
      m_emessageWindowsTaskbarCreatedMessage = ::user::e_message_undefined;

   }


   windowing::~windowing()
   {

   }


   void windowing::initialize_windowing()
   {

      ::windowing::windowing::initialize_windowing();

      register_windows_message();

   }

   
   void windowing::on_application_activate()
   {

      auto pdisplay = dynamic_cast<class display *>(display());

      pdisplay -> register_device_listener(::hardware::e_device_monitor);

      ::windowing::windowing::on_application_activate();

   }


   void windowing::defer_initialize_system_interaction()
   {

      if (m_psysteminteraction)
      {

         return;

      }

      m_psysteminteraction = create_system_interaction();

      if (!m_psysteminteraction)
      {

         throw ::exception(error_failed, "Failed to create system interaction");

      }

   }


   ::pointer<system_interaction>windowing::create_system_interaction()
   {

      auto psysteminteraction = create_newø < ::windowing_win32::system_interaction >();

      //psysteminteraction->display(e_display_none);

      //auto estatus = 

      //psysteminteraction->create_host(e_parallelization_synchronous);

      psysteminteraction->create_window(e_parallelization_asynchronous);

      //if(!estatus)
      //{

      //   return estatus;

      //}

      //add_object(psysteminteraction);

      return psysteminteraction;

   }


   void windowing::kick_idle()
   {

      ::win32::acme::windowing::windowing::kick_idle();

   }


   system_interaction * windowing::system_interaction()
   {

      if(!m_psysteminteraction)
      {

         defer_initialize_system_interaction();

      }

      return m_psysteminteraction;

   }




   void windowing::defer_term_ui()
   {

      if (m_psysteminteraction)
      {

         m_psysteminteraction->destroy_window();

      }

   }


   void windowing::finalize_windowing()
   {

      auto pdisplay = display();

      if (pdisplay)
      {

         pdisplay->finalize_display();

      }

      m_pacmedisplay.release();

      //m_pdisplay.release();

      ::windowing::windowing::finalize_windowing();

      m_psysteminteraction.release();

   }


   void windowing::destroy()
   {

      if (m_psysteminteraction)
      {

         m_psysteminteraction->destroy_window();

      }

      //auto estatus = 

      ::win32::acme::windowing::windowing::destroy();

      //if (!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;

   }


   //void windowing::destroy()
   //{

   //   auto estatus = ::windowing::windowing::destroy();

   //   return estatus;

   //}


   ::windowing_win32::window* windowing::_window(HWND hwnd)
   {

      if (::is_null(hwnd))
      {

         return nullptr;

      }

      if (!::IsWindow(hwnd))
      {

         return nullptr;

      }

      critical_section_lock synchronouslock(&m_criticalsection);

      auto operatingsystemwindow = ::as_operating_system_window(hwnd);

      auto pacmewindowingwindow = acme_windowing_window(operatingsystemwindow);

      if (::is_null(pacmewindowingwindow))
      {

         ///pwindow = allocateø ::windowing_win32::window();

         return nullptr;

      }

      ::cast < ::windowing_win32::window > p = pacmewindowingwindow;

      return p;

   }


   //::windowing::display* windowing::display()
   //{

   //   ::windowing::windowing::display();

   //   return m_pdisplay;

   //}




   //::acme::windowing::window* windowing::window(::acme::windowing::window * pacmewindowingwindow)
   //{

   //   HWND hwnd = as_hwnd(oswindow);

   //   auto pwindow = _window(hwnd);

   //   return pwindow;

   //}


   HWND windowing::zorder_to_hwnd(const zorder& zorder)
   {

      if (zorder.m_ezorder == e_zorder_normal)
      {

         if (::IsWindow((HWND)zorder.m_iZOrder))
         {

            return (HWND)zorder.m_iZOrder;

         }
         else
         {

            return nullptr;

         }

      }
      else if (zorder.m_ezorder == e_zorder_top)
      {

         return (HWND)HWND_TOP;

      }
      else if (zorder.m_ezorder == e_zorder_top_most)
      {

         return (HWND)HWND_TOPMOST;

      }
      else if (zorder.m_ezorder == e_zorder_bottom)
      {

         return (HWND)HWND_BOTTOM;

      }
      else if (zorder.m_ezorder == e_zorder_hwnd)
      {

         return (HWND)zorder.m_iZOrder;

      }
      else
      {

         return nullptr;

      }

   }


   zorder windowing::zorder_from_hwnd(HWND hwnd)
   {

      zorder zorder;

      if (hwnd == HWND_BOTTOM)
      {

         zorder.m_ezorder = e_zorder_bottom;

         zorder.m_iZOrder = 0;

      }
      else if (hwnd == HWND_NOTOPMOST)
      {

         zorder.m_ezorder = e_zorder_no_top_most;

         zorder.m_iZOrder = 0;

      }
      else if (hwnd == HWND_TOP)
      {

         zorder.m_ezorder = e_zorder_top;

         zorder.m_iZOrder = 0;

      }
      else if (hwnd == HWND_TOPMOST)
      {

         zorder.m_ezorder = e_zorder_top_most;

         zorder.m_iZOrder = 0;

      }
      else if (::IsWindow(hwnd))
      {

         zorder.m_ezorder = e_zorder_hwnd;

         zorder.m_iZOrder = (iptr)hwnd;

      }
      else
      {

         zorder.m_ezorder = e_zorder_top;

         zorder.m_iZOrder = 0;

      }

      return zorder;

   }


   void windowing::__synthesizes_creates_styles(::acme::user::interaction* pacmeuserinteraction, ::u32& nExStyle, ::u32& nStyle)
   {

      ::cast<::user::interaction> pinteraction = pacmeuserinteraction;

      if (!pinteraction)
      {

         nStyle = WS_POPUP | WS_SYSMENU;

      }

      if (pinteraction && pinteraction->m_bCompositedFrameWindow)
      {

#if defined(__REACTOS__)
         if (pinteraction->window() && pinteraction->window()->is_composite())
         {
            draw2d()->adjust_composited_window_styles(nExStyle, nStyle);
         }
         else
         {
            nExStyle &= ~WS_EX_LAYERED;
         }
#else
         draw2d()->adjust_composited_window_styles(nExStyle, nStyle);
#endif

         nStyle |= WS_POPUP;

         nStyle |= WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;

      }

      if (pinteraction && pinteraction->const_layout().sketch().is_visible())
      {

         nStyle |= WS_VISIBLE;

      }

      if (pinteraction && pinteraction->m_bToolWindow)
      {

         nExStyle |= WS_EX_TOOLWINDOW;

      }

      if (pinteraction && pinteraction->m_bAppWindow)
      {

         nExStyle |= WS_EX_APPWINDOW;

      }

   }


   ::windowing::window* windowing::get_desktop_window()
   {

      HWND hwnd = ::GetDesktopWindow();

      auto pwindow = _window(hwnd);

      return pwindow;

   }


   ::windowing::window* windowing::get_active_window(::thread* pthread)
   {

      itask itask;

      if (pthread)
      {

         itask = pthread->get_itask();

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

      if (::is_null(hwndActive))
      {

         return nullptr;

      }

      auto pwindow = _window(hwndActive);

      return pwindow;

   }


   //void windowing::clear_keyboard_focus(::user::element* pelementGainingFocusIfAny)
   //{



   //}


   ::acme::windowing::window* windowing::get_keyboard_focus(::thread* pthread)
   {

      itask itask;

      if (pthread)
      {

         itask = pthread->get_itask();

      }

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

      if (::is_null(hwndFocus))
      {

         return nullptr;

      }

      auto pwindow = _window(hwndFocus);

      return pwindow;

   }


   void windowing::get_app_wnda(::windows::hwnd_array& wnda)
   {

      EnumWindows(&windowing::GetAppsEnumWindowsProc, (lparam)&wnda);

   }


   //::pointer<::user::message>windowing::get_user_message(MESSAGE * pmsg)
   //{

   //   //throw ::exception(todo("message"));
   //   //throw ::exception(todo("interaction"));
   //   ::windowing::window * pwindow = nullptr;

   //   //if (pinteraction == nullptr && pmsg->hwnd != nullptr)
   //   //{

   //   //   if (pmsg->message == 126)
   //   //   {

   //   //      informationf("::user::e_message_display_change");

   //   //   }

   //   //   ::windowing::window * pimpl = psystem->impl_from_handle(pmsg->hwnd);

   //   //   if (pimpl != nullptr)
   //   //   {

   //   //      try
   //   //      {

   //   //         pinteraction = pimpl->system()interaction;

   //   //      }
   //   //      catch (...)
   //   //      {

   //   //         pinteraction = nullptr;

   //   //      }

   //   //   }

   //   //   if (pinteraction == nullptr)
   //   //   {

   //   //      pinteraction = pimpl;

   //   //   }

   //   //}

   //   //if (pinteraction != nullptr)
   //   //{

   //   //   return pinteraction->get_message_base(pmsg->message, pmsg->wParam, pmsg->lParam);

   //   //}

   //   auto pusermessage = allocateø ::user::message();

   //   if (!pusermessage)
   //   {

   //      return nullptr;

   //   }

   //   pusermessage->set(pmsg->oswindow, pwindow, pmsg->id(), pmsg->wParam, pmsg->lParam);

   //   return pusermessage;

   //}


   void windowing::set(message::key* pkey, const ::operating_system::window & operatingsystemwindow, ::windowing::window* pwindow, ::user::enum_message eusermessage, ::wparam wparam, ::lparam lparam)
   {

      pkey->m_nChar = static_cast<::u32>(wparam);

      pkey->m_nRepCnt = LOWORD(lparam);

      pkey->m_nFlags = HIWORD(lparam);

      pkey->m_nScanCode = ((lparam >> 16) & 0xff);

      pkey->m_bExt = (lparam & (1 << 24)) != 0;

      pkey->m_iVirtualKey = (::i32)MapLeftRightKeys(wparam, lparam);

      ::windowing::windowing::set(pkey, operatingsystemwindow, pwindow, eusermessage, wparam, lparam);

   }


   void windowing::set(::message::mouse *pmouse, const ::operating_system::window &operatingsystemwindow,
                       ::windowing::window *pwindow, ::user::enum_message eusermessage, ::wparam wparam,
                       ::lparam lparam)
   {

      //pmouse->m_nFlags = wparam;

      //pmouse->m_point = ::i32_point(lparam);

      //pmouse->m_bTranslated = true; // not in root coordinates

      //::ClientToScreen((HWND) pmouse->m_pacmewindowingwindow, (POINT *) &pmouse->m_point);

   }


   //void windowing::set_focus(::windowing::window * pwindow)
   //{

   //   auto pwindowFocus = as_hwnd(pwindow);

   //   HWND hwnd  = pwindow->m_
   //   if (pinteraction == nullptr)
   //   {

   //      ::set_focus(nullptr);

   //      return;

   //   }


   //   ::set_focus(pinteraction->get_safe_handle());

   //   if (pinteraction->get_wnd() != nullptr)
   //   {

   //      pinteraction->XXXSetFocus();

   //   }

   //   return;

   //}


   ::acme::windowing::window* windowing::get_mouse_capture(::thread* pthread)
   {

      itask itask;

      if (pthread)
      {

         itask = pthread->get_itask();

      }
      else
      {

         itask = ::current_itask();

      }

      auto hwndCapture = ::windows::get_mouse_capture(itask);

      if (::is_null(hwndCapture))
      {

         return nullptr;

      }

      auto pwindow = _window(hwndCapture);

      return pwindow;

   }


   bool windowing::defer_release_mouse_capture(::thread* pthread, ::acme::windowing::window* pwindowDeferRelease)
   {

      itask itask;

      if (pthread)
      {

         itask = pthread->get_itask();

      }
      else
      {

         itask = ::current_itask();

      }

      auto hwndCapture = ::windows::get_mouse_capture(itask);

      if (::is_null(hwndCapture))
      {

         return false;

      }

      auto hwndDeferRelease = ::as_HWND(pwindowDeferRelease->operating_system_window());

      if (hwndDeferRelease != hwndCapture)
      {

         return false;

      }

      bool bOk = ::windows::defer_release_mouse_capture(itask, hwndCapture);

      if (!bOk)
      {

         return false;

      }

      return true;

   }


   //HWND windowing::_get_mouse_capture(itask itask)
   //{

   //   GUITHREADINFO info = {};

   //   info.cbSize = sizeof(GUITHREADINFO);

   //   HWND hwndCapture = nullptr;

   //   if (GetGUIThreadInfo((DWORD)itask, &info))
   //   {

   //      hwndCapture = info.hwndCapture;

   //   }

   //   return hwndCapture;

   //}


   //void windowing::release_mouse_capture()
   //{

   //   if (!::ReleaseCapture())
   //   {

   //      //return error_failed;

   //      throw ::exception(error_null_pointer);

   //   }

   //   //return success;

   //}


   //void windowing::get_cursor_pos(::i32_point* ppoint)
   //{


   //   if (get_session()->m_bSystemSynchronizedCursor)
   //   {

   //      POINT point;

   //      ::GetCursorPos(&point);

   //      m_pointCursor.x = point.x;

   //      m_pointCursor.y = point.y;

   //   }

   //   if (ppoint != nullptr)
   //   {

   //      *ppoint = m_pointCursor;

   //   }

   //}


   //void windowing::set_cursor_position(const ::i32_point& point)
   //{

   //   if (!::SetCursorPos(point.x, point.y))
   //   {

   //      //return false;

   //   }

   //   //return tru;

   //}


   void windowing::erase_window(::acme::windowing::window* pacmewindowingwindow)
   {

      ::windows::windowing::erase_window(pacmewindowingwindow);

      //if (!m_windowmap.erase((::oswindow) as_hwnd(pwindow->oswindow())))
      //{

      //   //return ::error_failed;

      //}

      //return ::success;

   }



   ::windowing::cursor* windowing::get_cursor()
   {

      if (m_ecursor == e_cursor_none)
      {

         return nullptr;

      }
      else if (m_ecursor == e_cursor_default)
      {

         return get_cursor(m_ecursorDefault);

      }
      else
      {

         return get_cursor(m_ecursor);

      }

   }


   ::windowing::cursor* windowing::get_default_cursor()
   {

      return get_cursor(m_ecursorDefault);

   }


   //   enum_dialog_result windowing::message_box(const ::scoped_string & scopedstrMessage, const ::scoped_string & scopedstrTitle, const ::user::e_message_box & emessagebox)
   //   {
   //
   //      wstring wstrMessage(pszMessage);
   //
   //      wstring wstrTitle(pszTitle);
   //
   //      auto iResult = ::MessageBoxW(nullptr, wstrMessage, wstrTitle, emessagebox);
   //
   ////      auto strResult = message_box_result_to_string(iResult);
   //
   ////      return setrResult;
   //
   //      return (enum_dialog_result) iResult;
   //
   //   }


   int_bool windowing::point_is_window_origin(::i32_point ptHitTest,
                                              const ::operating_system::window &operatingsystemwindowExclude,
                                              ::i32 iMargin)
   {

      HWND hwndExclude = as_HWND(operatingsystemwindowExclude);

      auto phwnda = ::windows::get_top_level_windows();

      if (phwnda->is_empty())
      {

         return false;

      }

      ::RECT rectWindow;

      for (auto& hwnd : *phwnda)
      {

         if (hwnd != hwndExclude)
         {

            if (!IsWindowVisible(hwnd))
            {

               continue;

            }

            if (::GetWindowRect(hwnd, &rectWindow))
            {

               ::i32_rectangle rectangleHitTest;

               rectangleHitTest = rectWindow;

               rectangleHitTest.inflate(iMargin + 1);

               if (rectangleHitTest.contains(ptHitTest))
               {

                  return true;

               }

               //return true;

            }

         }

      }

      return false;

   }


   ::windows::hwnd_array windowing::_get_hwnda(const ::user::interaction_array& userinteractiona)
   {

      ::windows::hwnd_array hwnda;

      for (::i32 i = 0; i < userinteractiona.interaction_count(); i++)
      {

         ::pointer<::user::interaction>puserinteraction = userinteractiona.interaction_at(i);

         hwnda.add(::as_HWND(puserinteraction->operating_system_window()));

      }

      return hwnda;

   }


   ::pointer<::windowing::window>windowing::window_from_point(::aura::application* papp, const ::i32_point& point)
   {

      auto uia = *papp->m_puserinteractiona;

      ::windows::hwnd_array hwnda;

      hwnda = ::windows::get_hwnda(uia);

      ::windows::window_util::SortByZOrder(hwnda);

      for (::i32 i = 0; i < hwnda.get_count(); i++)
      {

         auto pacmewindowingwindow = acme_windowing_window(::as_operating_system_window(hwnda[i]));

         //auto puieWindow = uia.find_first(pacmewindowingwindow->user_interaction());

         auto puie = pacmewindowingwindow->_001FromPoint(point);

         if (puie != nullptr)
         {

            return puie;

         }

      }

      return nullptr;

   }


   //void windowing::windowing_post(const ::procedure& procedure)
   //{

   //   system()->post_procedure(procedure);

   //}


   bool windowing::_is_window(HWND hwnd)
   {

      if (!::IsWindow(hwnd))
      {

         return false;

      }

      return true;

   }


   //::pointer<::user::interaction>windowing::create_system_window()
   //{

   //   auto psysteminteraction = create_newø < system_interaction >();

   //   psysteminteraction->display(e_display_none);

   //   if (!psysteminteraction->create_host())
   //   {

   //      return nullptr;

   //   }

   //   return psysteminteraction;

   //}


   BOOL CALLBACK windowing::GetAppsEnumWindowsProc(HWND hwnd, LPARAM lParam)
   {

      ::windows::hwnd_array* phwnda = (::windows::hwnd_array*)lParam;

      phwnda->add(hwnd);

      return true;

   }


   //void windowing::set(::message::key * pkey, ::acme::windowing::window * pacmewindowingwindow, ::windowing::window * pwindow, ::user::enum_message eusermessage, ::wparam wparam, ::lparam lparam)
   //{


   //}


   //void windowing::set(::message::mouse * pmouse, ::acme::windowing::window * pacmewindowingwindow, ::windowing::window * pwindow, ::user::enum_message eusermessage, ::wparam wparam, ::lparam lparam)
   //{


   //}


   void windowing::initialize_keyboard(::windowing::keyboard* pkeyboard)
   {

      for (::i8 ch = 'A'; ch <= 'Z'; ch++)
      {

         pkeyboard->m_mapKey[ch] = (::user::e_key_a + (ch - 'A')).m_eenum;

      }

      for (::i8 ch = '0'; ch <= '9'; ch++)
      {

         pkeyboard->m_mapKey[ch] = (::user::e_key_0 + (ch - '0')).m_eenum;

      }

      pkeyboard->m_mapKey[VK_LEFT] = ::user::e_key_left;
      pkeyboard->m_mapKey[VK_RIGHT] = ::user::e_key_right;
      pkeyboard->m_mapKey[VK_UP] = ::user::e_key_up;
      pkeyboard->m_mapKey[VK_DOWN] = ::user::e_key_down;
      pkeyboard->m_mapKey[VK_DELETE] = ::user::e_key_delete;
      pkeyboard->m_mapKey[VK_BACK] = ::user::e_key_back;
      pkeyboard->m_mapKey[VK_RETURN] = ::user::e_key_return;
      pkeyboard->m_mapKey[VK_SPACE] = ::user::e_key_space;
      pkeyboard->m_mapKey[VK_HOME] = ::user::e_key_home;
      pkeyboard->m_mapKey[VK_END] = ::user::e_key_end;
      pkeyboard->m_mapKey[VK_PRIOR] = ::user::e_key_page_up;
      pkeyboard->m_mapKey[VK_NEXT] = ::user::e_key_page_down;
      pkeyboard->m_mapKey[VK_TAB] = ::user::e_key_tab;
      pkeyboard->m_mapKey[VK_ESCAPE] = ::user::e_key_escape;
      pkeyboard->m_mapKey[VK_TAB] = ::user::e_key_tab;
      pkeyboard->m_mapKey[VK_F1] = ::user::e_key_f1;
      pkeyboard->m_mapKey[VK_F2] = ::user::e_key_f2;
      pkeyboard->m_mapKey[VK_F3] = ::user::e_key_f3;
      pkeyboard->m_mapKey[VK_F4] = ::user::e_key_f4;
      pkeyboard->m_mapKey[VK_F5] = ::user::e_key_f5;
      pkeyboard->m_mapKey[VK_F6] = ::user::e_key_f6;
      pkeyboard->m_mapKey[VK_F7] = ::user::e_key_f7;
      pkeyboard->m_mapKey[VK_F8] = ::user::e_key_f8;
      pkeyboard->m_mapKey[VK_F9] = ::user::e_key_f9;
      pkeyboard->m_mapKey[VK_F10] = ::user::e_key_f10;
      pkeyboard->m_mapKey[VK_F11] = ::user::e_key_f11;
      pkeyboard->m_mapKey[VK_F12] = ::user::e_key_f12;
      pkeyboard->m_mapKey[VK_LSHIFT] = ::user::e_key_left_shift;
      pkeyboard->m_mapKey[VK_RSHIFT] = ::user::e_key_right_shift;
      pkeyboard->m_mapKey[VK_LCONTROL] = ::user::e_key_left_control;
      pkeyboard->m_mapKey[VK_RCONTROL] = ::user::e_key_right_control;
      pkeyboard->m_mapKey[VK_LMENU] = ::user::e_key_left_alt;
      pkeyboard->m_mapKey[VK_RMENU] = ::user::e_key_right_alt;

   }


   bool windowing::is_window(::acme::windowing::window * pacmewindowingwindow)
   {

      auto hwnd = ::as_HWND(pacmewindowingwindow->operating_system_window());

      if (::IsWindow(hwnd))
      {

         return false;

      }

      return true;

   }


   void windowing::lock_set_foreground_window(bool bLock)
   {

      if (bLock)
      {

         if (!LockSetForegroundWindow(LSFW_LOCK))
         {

            //return error_last_error;
            throw ::exception(error_null_pointer);

         }

      }
      else
      {

         if (!LockSetForegroundWindow(LSFW_UNLOCK))
         {

            //return error_last_error;
            throw ::exception(error_null_pointer);

         }

      }

      //return ::success;

   }


   //void windowing::get_cursor_position(::i32_point* ppoint)
   //{

   //   ::GetCursorPos((POINT *) ppoint);

   //}


   //#ifdef WINDOWS_DESKTOP
//
//                  CHOOSECOLOR cc;
//
//                  ::color::color crCustColors[16];
//
//                  // init-::i32 this array did not affect the mouse problem
//                  // ::u32 idx ;
//                  // for (idx=0; idx<16; idx++) {
//                  // crCustColors[idx] = rgb(idx, idx, idx) ;
//                  // }
//
//                  ZeroMemory(&cc, sizeof(cc));
//                  cc.lStructSize = sizeof(CHOOSECOLOR);
//                  cc.rgbResult = rgb(0, 0, 0);
//                  cc.lpCustColors = (::color::color *) crCustColors;
//
//                  cc.Flags = CC_RGBINIT | CC_FULLOPEN;
//                  cc.hwndOwner = get_safe_handle() ; // this hangs parent, as well as me
//
//                  if (::ChooseColor(&cc))
//                  {
//
//                     m_eattribute |= ::user::rich_text::attribute_foreground;
//
//                     m_formata[0]->m_colorForeground = cc.rgbResult | (255 << 24);
//
//                     update_data(true);
//
//                  }
//#endif


//   bool user::modal_get_color(::user::interaction * puiOwner, ::color::hls & hls)
//   {
//
//#ifdef WINDOWS_DESKTOP
//
//      CHOOSECOLOR cc;
//      ::color::color crCustColors[16];
//
//      // init-::i32 this array did not affect the mouse problem
//      // ::u32 idx ;
//      // for (idx=0; idx<16; idx++) {
//      // crCustColors[idx] = rgb(idx, idx, idx) ;
//      // }
//
//      ::color::color color(hls);
//
//      ZeroMemory(&cc, sizeof(cc));
//      cc.lStructSize = sizeof(CHOOSECOLOR);
//      cc.rgbResult = c.get_rgb();
//      cc.lpCustColors = (::color::color *)crCustColors;
//
//      cc.Flags = CC_RGBINIT | CC_FULLOPEN;
//      cc.hwndOwner = puiOwner->get_safe_handle(); // this hangs parent, as well as me
//
//      if (::ChooseColor(&cc))
//      {
//
//         c.set_COLORREF(cc.rgbResult | (255 << 24));
//
//         c.get_hls(hls);
//
//         return true;
//
//      }
//
//      return false;
//
//#else
//
//      auto puser = user();
//
//      puser->will_use_impact_hint("color_selection_impact");
//
//      auto pdocument = m_mapimpactsystem["color_selection_impact"]->open_document_file(puiOwner->get_application(), ::e_type_null, __visible(true));
//
//      ::pointer<::userex::color_impact>pimpact = pdocument->get_typed_impact < ::userex::color_impact >();
//
//      ::pointer<::user::frame_window>pframe = pimpact->top_level_frame();
//
//      pframe->set_owner(puiOwner);
//
//      pframe->_001RunModalLoop();
//
//      hls = pimpact->m_hls;
//
//      return true;
//
//#endif
//
//
//   }


   string windowing::_get_window_text_timeout(HWND hwnd,
                                              const class time &timeSendMessageMax)
   {

      //auto hwnd = ::as_HWND(hwnd);

      return windows::get_window_text_timeout(::as_operating_system_window(hwnd), timeSendMessageMax);

   }


   void windowing::run()
   {

      ::win32::acme::windowing::windowing::run();

   }


   void windowing::windowing_post_quit()
   {

      ::win32::acme::windowing::windowing::windowing_post_quit();

   }



   bool windowing::_top_level_contains_name(const ::scoped_string & scopedstr)
   {

      return ::windows::_top_level_contains_predicate([this, scopedstr](HWND hwnd)
         {

            //PSEUDO-Code ::i8 sz[1024]; GetWindowTextA(sz,1024, oswindow); return !strcmp(sz, str.c_str());

            //auto operatingsystemwindow = pacmewindowingwindow->operating_system_window();

            string strWindowText = _get_window_text_timeout(hwnd, 200_ms);

            //string strWindowText = _get_window_text_timeout(operatingsystemwindow, 200_ms);

            return strWindowText.case_insensitive_contains(scopedstr);

         });

   }


   bool windowing::_visible_top_level_contains_name(const ::scoped_string & scopedstr)
   {

      return ::windows::_top_level_contains_predicate([this, scopedstr](HWND hwnd)
         {

            //PSEUDO-Code ::i8 sz[1024]; GetWindowTextA(sz,1024, oswindow); return !strcmp(sz, str.c_str());
            //auto operatingsystemwindow = pacmewindowingwindow->operating_system_window();

            //auto hwnd = ::as_HWND(operatingsystemwindow);

            if (!::IsWindowVisible((HWND)hwnd))
            {

               return false;

            }

            string strWindowText = _get_window_text_timeout(hwnd, 50_ms);

            return strWindowText.case_insensitive_contains(scopedstr);

         });

   }


   bool windowing::dark_mode()
   {

      if (!m_psysteminteraction)
      {

         defer_initialize_system_interaction();

      }

      return ::win32::acme::windowing::windowing::dark_mode();

   }


   void windowing::set_dark_mode(bool bDarkMode)
   {

      ::win32::acme::windowing::windowing::set_dark_mode(bDarkMode);

   }


   bool windowing::_visible_top_level_contains_all_names(const string_array_base& stra)
   {

      return ::windows::_top_level_contains_predicate([this, &stra](HWND hwnd)
         {

            //PSEUDO-Code ::i8 sz[1024]; GetWindowTextA(sz,1024, oswindow); return !strcmp(sz, str.c_str());

            //auto operatingsystemwindow = pacmewindowingwindow->operating_system_window();

            //auto hwnd = ::as_HWND(operatingsystemwindow);

            if (!::IsWindowVisible(hwnd))
            {

               return false;

            }

            string strWindowText = _get_window_text_timeout(hwnd, 50_ms);

            for (auto& str : stra)
            {

               if (!strWindowText.case_insensitive_contains(str))
               {

                  return false;

               }

            }

            return true;

         });

   }


   //void windowing::install_keyboard_hook(::matter* pmatterListener)
   //{

   //   //auto estatus = 

   //   ::keyboard_hook::install(pmatterListener);

   //   fork([]()
   //      {

   //         ::keyboard_hook::run();

   //      });

   //}


   //void windowing::uninstall_keyboard_hook(::matter* pmatterListener)
   //{

   //   ::keyboard_hook::uninstall(pmatterListener);

   //}


   //void windowing::install_mouse_hook(::matter* pmatterListener)
   //{

   //   ::mouse_hook::install(pmatterListener);

   //   fork([]()
   //      {

   //         ::mouse_hook::run();

   //      });

   //}


   //void windowing::uninstall_mouse_hook(::matter* pmatterListener)
   //{

   //   ::mouse_hook::uninstall(pmatterListener);

   //}


   void windowing::register_windows_message()
   {

      if (m_emessageWindowsTaskbarCreatedMessage == ::user::e_message_undefined)
      {

         m_emessageWindowsTaskbarCreatedMessage = (::user::enum_message)RegisterWindowMessageW(L"TaskbarCreated");

      }

   }


   ::pointer < ::user::interaction > windowing::create_message_window(const ::scoped_string & scopedstrName, ::user::interaction_listener* pinteractionlistener)
   {

      auto pmessagewindow = create_newø < message_window >();

      pmessagewindow->create_message_window(scopedstrName, pinteractionlistener);

      return pmessagewindow;

   }


   void windowing::set_mouse_cursor2(::windowing::cursor* pcursor)
   {

      HCURSOR hcursor = nullptr;

      if (::is_set(pcursor))
      {
         
         ::cast < ::windowing_win32::cursor > pwindowingwin32cursor = pcursor;


         hcursor = (HCURSOR)pwindowingwin32cursor->m_hcursor;

         if (hcursor == nullptr)
         {

            //auto estatus =

            pcursor->_create_os_cursor();

            //if (!estatus)
            //{

            //   return estatus;

            //};

            hcursor = (HCURSOR)pwindowingwin32cursor->m_hcursor;

            //if (!hcursor)
            //{

            //   return error_resource;

            //}

         }

      }

      // At windows SetMouseCursor(nullptr) removes the cursor from screen
      // similar apis in other platforms behave the same?

      ::SetCursor(hcursor);

   }


   ::i32 windowing::system_metrics_get_cx_icon_spacing()
   {

      return ::GetSystemMetrics(SM_CXICONSPACING);

   }


   ::i32 windowing::system_metrics_get_cy_icon_spacing()
   {

      return ::GetSystemMetrics(SM_CYICONSPACING);

   }


   ::i32 windowing::system_metrics_get_cx_icon()
   {

      return ::GetSystemMetrics(SM_CXICON);

   }


   ::i32 windowing::system_metrics_get_cy_icon()
   {

      return ::GetSystemMetrics(SM_CYICON);

   }


   ::i32 windowing::system_metrics_get_cy_caption()
   {

      return ::GetSystemMetrics(SM_CYCAPTION);

   }


} // namespace windowing_win32



