// Created by camilo on 2022-01-21 05:05 PM <3ThomasBorregaardSorensen
#include "platform.h"
#include "acme/operating_system/windows/windows_xp_compat.h"
#include "window.h"
#include "acme/nano/graphics/context.h"
#include "acme/operating_system/windows/windowing.h"
// #include "user.h"
#include "acme/parallelization/task.h"
//#include "acme/parallelization/task.h"
//#include "acme/nano/nano.h"
//#include "acme/nano/user/button.h"
// #include "acme/nano/user/message_box.h"
#include "acme/operating_system/windows/windows.h"
#include "acme/platform/system.h"
#include "acme/user/micro/elemental.h"
#include "acme/user/user/frame_interaction.h"
#include "acme/user/user/interaction.h"
#include "acme/user/user/mouse.h"
#include "acme/windowing/display.h"
#include "acme/windowing/windowing.h"
#include "windowing.h"


void win32_post(HWND hwnd, const ::procedure& procedure)
{

   auto p = procedure.m_p;

   p->increment_reference_count();

   PostMessage(hwnd, WM_APP+ 876, 0, (LPARAM) p);

}


void win32_send(HWND hwnd, const ::procedure& procedure)
{

   auto p = procedure.m_p;

   p->increment_reference_count();

   SendMessage(hwnd, WM_APP + 876, 0, (LPARAM)p);

}

CLASS_DECL_ACME bool _c_simple_message_loop_step();

CLASS_DECL_ACME string task_get_name();
CLASS_DECL_ACME void task_set_name(const ::scoped_string & scopedstrName);


class CLASS_DECL_ACME scoped_task_name
{
public:

   ::string       m_strTask;

   scoped_task_name(const ::scoped_string & scopedstrTask)
   {

      m_strTask = ::task_get_name();

      ::task_set_name(scopedstrTask);

   }


   ~scoped_task_name()
   {

      ::task_set_name(m_strTask);

   }


};


namespace win32
{


   namespace acme
   {


      namespace windowing
      {


         window::window()
         {

            
            m_bSizeMoveMode = false;
            //      m_bDestroy = false;
            //hwnd = nullptr;
            m_hmenuSystem = nullptr;
            m_bNcActive = false;
         }


         window::~window()
         {

            //delete_drawing_objects();

         }


         iptr window::_get_style() const
         {

            return _get_window_long_ptr(GWL_STYLE);

         }


         iptr window::_get_ex_style() const
         {

            return _get_window_long_ptr(GWL_EXSTYLE);

         }


         bool window::_set_style(iptr iStyle)
         {

            return _set_window_long_ptr(GWL_STYLE, iStyle);

         }


         bool window::_set_ex_style(iptr iExStyle)
         {

            return _set_window_long_ptr(GWL_EXSTYLE, iExStyle);

         }


         bool window::_modify_style(iptr dwRemove, iptr dwAdd, ::u32 nFlags)
         {

            auto nStyleOld = _get_style();

            auto nStyleNew = nStyleOld & ~dwRemove;

            nStyleNew |= dwAdd;

            if (nStyleNew != nStyleOld)
            {

               _set_style(nStyleNew);

               if (nFlags)
               {

                  ::SetWindowPos(::as_HWND(this->operating_system_window()),
                                 0, 0, 0, 0, 0,
                                 SWP_NOSIZE
                                 | SWP_NOZORDER
                                 | SWP_NOMOVE
                                 | SWP_NOACTIVATE
                                 | nFlags);

               }

            }

            return true;

         }


         bool window::_modify_ex_style(iptr dwRemove, iptr dwAdd, ::u32 nFlags)
         {

            auto nExStyleOld = _get_ex_style();

            auto nExStyleNew = nExStyleOld & ~dwRemove;

            nExStyleNew |= dwAdd;

            if (nExStyleNew != nExStyleOld)
            {

               _set_ex_style(nExStyleNew);

               if (nFlags)
               {

                  ::SetWindowPos(::as_HWND(this->operating_system_window()),
                                 0, 0, 0, 0, 0,
                                 SWP_NOSIZE
                                 | SWP_NOZORDER
                                 | SWP_NOMOVE
                                 | SWP_NOACTIVATE
                                 | nFlags);

               }

            }

            return true;

         }



         iptr window::_get_window_long_ptr(::i32 nIndex) const
         {

            HWND hwnd = ::as_HWND(this->operating_system_window());

            auto iptr = GetWindowLongPtr(hwnd, nIndex);

            return iptr;

         }


         bool window::_set_window_long_ptr(::i32 nIndex, iptr i)
         {

            HWND hwnd = ::as_HWND(this->operating_system_window());

            SetWindowLongPtr(hwnd, nIndex, i);

            return true;

         }


         void window::create_window(enum_parallelization eparallelization)
         {

            user_call(eparallelization, [this]()
            {

               _create_window();

            });

         }


         void window::_create_window()
         {


            auto windowclass= m_pacmeuserinteraction->_get_window_class();

            HWND hwndParent = nullptr;

            auto pacmeuserinteractionParent = m_pacmeuserinteraction->m_pacmeuserinteractionParent;

            if (pacmeuserinteractionParent)
            {

               hwndParent = ::as_HWND(pacmeuserinteractionParent->operating_system_window());

            }

            //::cast < ::win32::acme::windowing::windowing > pacmewindowingwindow = ::system()->acme_windowing();

            // if (!g_bNanoWindowClassRegistered)
            // {
            //
            //    acmeregister_nano_window_class();
            //
            // }
            //
            wstring wstrTitle(m_pacmeuserinteraction->get_title());

            //auto hinstanceWndProc = ::windows::window::s_window_procedure_hinstance();

            m_ptask = ::get_task();

            auto r = m_pacmeuserinteraction->initial_frame_rectangle();

            ::cast < ::acme::user::frame_interaction > pframeinteraction = m_pacmeuserinteraction;

            auto iStyle = m_pacmeuserinteraction->get_style_for_creating_window();

            if (iStyle < 0)
            {

               iStyle = WS_POPUP | WS_SYSMENU;

            }

            auto iExStyle = m_pacmeuserinteraction->get_ex_style_for_creating_window();

            if (iExStyle < 0)
            {

               iExStyle = 0;

            }

            if (pframeinteraction && pframeinteraction->m_bTopMost)
            {

               iExStyle |= WS_EX_TOPMOST;

            }

            if (is_translucent())
            {

               iExStyle |= WS_EX_LAYERED;

            }

            HWND hwnd = CreateWindowEx(
               (DWORD) iExStyle,
               windowclass.m_wstrClassName,
               wstrTitle,
               (DWORD) iStyle,
               r.left,
               r.top,
               r.width(),
               r.height(),
               hwndParent, NULL, (HINSTANCE) windowclass.m_hinstance,
               (::windows::window *)this);

            if (hwnd == NULL)
            {

               throw ::exception(error_failed, "Failed to create acme nano window.");

               return;

            }


            HICON hiconBig = (HICON) m_pacmeuserinteraction->m_pHICON_Big;

            HICON hiconSmall = (HICON) m_pacmeuserinteraction->m_pHICON_Small;

            if (hiconBig)
            {

               ::SendMessage(hwnd, WM_SETICON, ICON_BIG,   (LPARAM)hiconBig);

            }


            if (hiconSmall)
            {

               ::SendMessage(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hiconSmall);

            }
            //nanowindowimplementationa().add(this);



            //system()->window_

         }


         void window::destroy_window()
         {

            main_sendø()
               << [this]()
               {

                  auto hwnd = ::as_HWND(this->operating_system_window());

                  if (!::DestroyWindow(hwnd))
                  {

                     informationf("window::destroy_window Failed to destroy window");

                  }
                  else
                  {

                     informationf("window::destroy_window Window destroyed!!");

                  }

               };

            destroy();

         }


         void window::display(::e_display edisplay, const ::user::activation &useractivation)
         {
            user_post([this, edisplay, useractivation]()
            {
               auto hwnd = ::as_HWND(this->operating_system_window());
               if (hwnd == nullptr)
               {
                  return;
               }
               switch (edisplay.m_cflag)
               {
                  case e_display_default:
                     ShowWindow(hwnd, SW_SHOW);
                     break;
                  case e_display_iconic:
                     ShowWindow(hwnd, SW_MINIMIZE);
                     break;
                  case e_display_zoomed:
                     ShowWindow(hwnd, SW_MAXIMIZE);
                     break;
                  case e_display_full_screen:
                     ShowWindow(hwnd, SW_MAXIMIZE);
                     break;
                  case e_display_normal:
                     ShowWindow(hwnd, SW_RESTORE);
                     break;
                  case e_display_hide:
                     ShowWindow(hwnd, SW_HIDE);
                     break;
                  case e_display_center:
                  {

                     ::i32_size sizeMainScreen = system()->acme_windowing()->acme_display()->get_main_screen_size();

                     auto rectangle = get_window_rectangle();

                     ::i32_point point = sizeMainScreen / 2 - rectangle.size() / 2;

                     set_window_position(::as_operating_system_window(HWND_TOP),
                        point,
                        {},
                        SWP_NOSIZE);

                     ShowWindow(hwnd, SW_SHOW);

                  }
                     break;
                  default:
                     ShowWindow(hwnd, SW_SHOW);
                     break;
               }

               if (edisplay != e_display_hide && is_translucent())
               {

                  _update_layered_window();

               }
            });

         }


         //void window::on_char(::i32 iChar)
         //{

         //   m_pacmeuserinteraction->on_char(iChar);

         //}


         void window::_draw(HDC hdc)
         {

            ::i32_rectangle r;

            auto hwnd = ::as_HWND(this->operating_system_window());

            GetWindowRect(hwnd, (LPRECT)&r);

            HGDIOBJ hbrushOld = ::GetCurrentObject(hdc, OBJ_BRUSH);
            HGDIOBJ hfontOld = ::GetCurrentObject(hdc, OBJ_FONT);
            HGDIOBJ hpenOld = ::GetCurrentObject(hdc, OBJ_PEN);

            {

               system()->do_graphics_factory();

               constructø(m_pnanodevice);

               m_pnanodevice->attach(hdc, { ::width(r), ::height(r) }, 0);

               on_window_paint(m_pnanodevice);

            }

            ::SelectObject(hdc, hpenOld);
            ::SelectObject(hdc, hfontOld);
            ::SelectObject(hdc, hbrushOld);

         }


         void window::set_translucent(bool bTranslucent)
         {

            ::acme::windowing::window::set_translucent(bTranslucent);

            if (_is_window())
            {

               if (bTranslucent)
               {

                  _modify_ex_style(0, WS_EX_LAYERED, SWP_FRAMECHANGED);

               }
               else
               {

                  _modify_ex_style(WS_EX_LAYERED, 0, SWP_FRAMECHANGED);

               }

               post_redraw();

            }

         }


         void window::_update_layered_window()
         {

            if (!m_pacmeuserinteraction || !m_pacmeuserinteraction->m_bNanoPaint)
            {

               return;

            }

            auto hwnd = ::as_HWND(this->operating_system_window());

            if (!::IsWindow(hwnd))
            {

               return;

            }

            RECT rcWindow{};

            if (!::GetWindowRect(hwnd, &rcWindow))
            {

               return;

            }

            int iWidth = rcWindow.right - rcWindow.left;
            int iHeight = rcWindow.bottom - rcWindow.top;

            if (iWidth <= 0 || iHeight <= 0)
            {

               return;

            }

            HDC hdcScreen = ::GetDC(nullptr);

            if (!hdcScreen)
            {

               return;

            }

            HDC hdcMem = ::CreateCompatibleDC(hdcScreen);

            if (!hdcMem)
            {

               ::ReleaseDC(nullptr, hdcScreen);

               return;

            }

            BITMAPINFO bmi{};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = iWidth;
            bmi.bmiHeader.biHeight = -iHeight; // top-down 32bpp DIB for premultiplied ARGB
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;

            void * pBits = nullptr;
            HBITMAP hbitmap = ::CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &pBits, nullptr, 0);

            if (hbitmap && pBits)
            {

               ::memory_set(pBits, 0, (memsize)iWidth * (memsize)iHeight * 4);

               HGDIOBJ hbitmapOld = ::SelectObject(hdcMem, hbitmap);

               {

                  system()->do_graphics_factory();

                  constructø(m_pnanodevice);

                  m_pnanodevice->attach(pBits, { iWidth, iHeight }, 1);

                  on_window_paint(m_pnanodevice);

                  m_pnanodevice.release();

               }

               POINT ptDst{ rcWindow.left, rcWindow.top };
               SIZE sizeWnd{ iWidth, iHeight };
               POINT ptSrc{ 0, 0 };
               BLENDFUNCTION blend{};
               blend.BlendOp = AC_SRC_OVER;
               blend.BlendFlags = 0;
               blend.SourceConstantAlpha = m_uOpacity;
               blend.AlphaFormat = AC_SRC_ALPHA;

               ::UpdateLayeredWindow(hwnd, hdcScreen, &ptDst, &sizeWnd, hdcMem, &ptSrc, 0, &blend, ULW_ALPHA);

               ::SelectObject(hdcMem, hbitmapOld);

               ::DeleteObject(hbitmap);

            }

            ::DeleteDC(hdcMem);

            ::ReleaseDC(nullptr, hdcScreen);

         }


         //bool window::is_active()
         //{

         //   return m_pm_bNcActive;

         //}


         //void window::draw_children(HDC hdc)
         //{

         //   for (auto & pchild: m_childa)
         //   {

         //      pchild->on_draw(hdc);

         //   }

         //}

         //void window::delete_drawing_objects()
         //{

         //   //if (m_hbrushWindow)
         //   //{

         //   //   ::DeleteObject(m_hbrushWindow);

         //   //   m_hbrushWindow = nullptr;

         //   //}

         //   //if (m_hpenBorder)
         //   //{

         //   //   ::DeleteObject(m_hpenBorder);

         //   //   m_hpenBorder = nullptr;

         //   //}


         //   //if (m_hpenBorderFocus)
         //   //{

         //   //   ::DeleteObject(m_hpenBorderFocus);

         //   //   m_hpenBorderFocus = nullptr;

         //   //}

         //   m_pacmeuserinteraction->delete_drawing_objects();

         //}


         //bool window::get_dark_mode()
         //{

         //   return !_is_light_theme();

         //}


         //void window::create_drawing_objects()
         //{

         //   //if (m_hfont == nullptr)
         //   //{

         //   //   HDC hdc = ::GetDC(hwnd);
         //   //   ::i32 nHeight = -MulDiv(14, GetDeviceCaps(hdc, LOGPIXELSY), 72);
         //   //   m_hfont = ::CreateFontW(nHeight, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, OUT_OUTLINE_PRECIS,
         //   //                           CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FF_SWISS, L"Segoe UI");
         //   //   ::ReleaseDC(hwnd, hdc);

         //   //}

         //   //bool bDarkMode = get_dark_mode();

         //   //if (bDarkMode)
         //   //{

         //   //   m_crWindow = RGB(0, 0, 0);
         //   //   m_crText = RGB(255, 255, 255);
         //   //   m_crFocus = RGB(2, 128, 255);

         //   //} else
         //   //{

         //   //   m_crWindow = RGB(255, 255, 255);
         //   //   m_crText = RGB(0, 0, 0);
         //   //   m_crFocus = RGB(1, 64, 128);

         //   //}

         //   //m_hbrushWindow = CreateSolidBrush(m_crWindow);
         //   //m_hpenBorder = CreatePen(PS_SOLID, 1, m_crText);
         //   //m_hpenBorderFocus = CreatePen(PS_SOLID, 1, m_crFocus);

         //   m_pacmeuserinteraction->create_drawing_objects();

         //}

         //void window::update_drawing_objects()
         //{

         //   delete_drawing_objects();
         //   create_drawing_objects();


         //}


         //::atom window::hit_test(::i32 x, ::i32 y)
         //{
         //
         //   for (::i32 i = 0; i < m_iButtonCount; i++)
         //   {
         //      if (m_buttona[i].m_rectangle.contains(i32_point(x, y)))
         //      {
         //
         //         return m_buttona[i].m_edialogresult;
         //
         //      }
         //
         //   }
         //
         //   return e_dialog_result_none;
         //
         //}
         //

         //void window::on_left_button_down(::user::mouse* pmouse)
         //{

         //   //SetCapture(hwnd);

         //   //m_atomLeftButtonDown = hit_test(x, y);

         //   //if (m_pdragmove && m_atomLeftButtonDown == e_dialog_result_none)
         //   //{

         //   //   m_pdragmove->m_bLButtonDown = true;

         //   //   m_pdragmove->m_bDrag = false;

         //   //   i32_point pointCursor(x, y);

         //   //   pointCursor += m_rectangle.origin();

         //   //   m_pdragmove->m_pointLButtonDown = pointCursor;

         //   //   m_pdragmove->m_sizeLButtonDownOffset = m_pdragmove->m_pointLButtonDown - m_rectangle.origin();

         //   //   return;

         //   //}

         //   m_pacmeuserinteraction->on_left_button_down(pmouse);

         //}


         //void window::on_left_button_up(::user::mouse* pmouse)
         //{

         //   //ReleaseCapture();

         //   //if (m_pdragmove && (m_pdragmove->m_bLButtonDown || m_pdragmove->m_bDrag))
         //   //{

         //   //   m_pdragmove->m_bLButtonDown = false;

         //   //   m_pdragmove->m_bDrag = false;

         //   //   return;

         //   //}

         //   //m_atomLeftButtonUp = hit_test(x, y);

         //   //if (m_atomLeftButtonUp == m_atomLeftButtonDown && m_atomLeftButtonUp != e_dialog_result_none)
         //   //{

         //   //   m_atomResult = m_atomLeftButtonUp;

         //   //   on_click(m_atomResult);

         //   //}

         //   m_pacmeuserinteraction->on_left_button_up(pmouse);

         //}

         //void window::on_mouse_move(::user::mouse* pmouse)
         //{

         //   //if (m_pdragmove && m_pdragmove->m_bLButtonDown)
         //   //{

         //   //   ::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));

         //   //   if (!m_pdragmove->m_bDrag)
         //   //   {

         //   //      m_pdragmove->m_bDrag = true;

         //   //      i32_point pointCursor(x, y);

         //   //      pointCursor += m_rectangle.origin();

         //   //      auto point = pointCursor - m_pdragmove->m_sizeLButtonDownOffset;

         //   //      move_to(pmouse);

         //   //      m_pdragmove->m_bDrag = false;

         //   //   }

         //   //   return;

         //   //}

         //   m_pacmeuserinteraction->on_mouse_move(pmouse);

         //}


         //void window::on_right_button_down(::user::mouse* pmouse)
         //{

         //   //SetCapture(hwnd);

         //   //m_atomLeftButtonDown = hit_test(x, y);

         //   //if (m_pdragmove && m_atomLeftButtonDown == e_dialog_result_none)
         //   //{

         //   //   m_pdragmove->m_bLButtonDown = true;

         //   //   m_pdragmove->m_bDrag = false;

         //   //   i32_point pointCursor(x, y);

         //   //   pointCursor += m_rectangle.origin();

         //   //   m_pdragmove->m_pointLButtonDown = pointCursor;

         //   //   m_pdragmove->m_sizeLButtonDownOffset = m_pdragmove->m_pointLButtonDown - m_rectangle.origin();

         //   //   return;

         //   //}

         //   m_pacmeuserinteraction->on_right_button_down(pmouse);

         //}


         //void window::on_right_button_up(::user::mouse* pmouse)
         //{

         //   //ReleaseCapture();

         //   //if (m_pdragmove && (m_pdragmove->m_bLButtonDown || m_pdragmove->m_bDrag))
         //   //{

         //   //   m_pdragmove->m_bLButtonDown = false;

         //   //   m_pdragmove->m_bDrag = false;

         //   //   return;

         //   //}

         //   //m_atomLeftButtonUp = hit_test(x, y);

         //   //if (m_atomLeftButtonUp == m_atomLeftButtonDown && m_atomLeftButtonUp != e_dialog_result_none)
         //   //{

         //   //   m_atomResult = m_atomLeftButtonUp;

         //   //   on_click(m_atomResult);

         //   //}

         //   m_pacmeuserinteraction->on_right_button_up(pmouse);

         //}



         //::payload window::get_result()
         //{

         //   return m_pacmeuserinteraction->get_result();

         //}




         //::micro::child * window::hit_test(const ::i32_point & point, ::user::e_zorder ezorder)
         //{

         //   return m_pacmeuserinteraction->hit_test(point);

         //}


      //LRESULT CALLBACK ::micro::message_box::s_window_procedure(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
      //{
      //if (msg == WM_NCCREATE)
      //{
      //
      //   CREATESTRUCT * pcreatestruct = (CREATESTRUCT *)lParam;
      //   SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)pcreatestruct->lpCreateParams);
      //
      //}
      //::micro::message_box * pwindow = (::micro::message_box *)GetWindowLongPtr(hwnd, GWLP_USERDATA);
      //
      //if (!pwindow)
      //{
      //   return DefWindowProc(hwnd, msg, wParam, lParam);
      //}
      //return pwindow->window_procedure(msg, wParam, lParam);
      //
      //}


         //void * window::__win32_HWND()
         //{

         //   return (void *) hwnd;

         //}


         bool window::_is_light_theme()
         {
#if defined(WINDOWS_XP)
            return ca2_xp_is_light_theme();
#else

            DWORD dwBuffer;

            DWORD dwSize = sizeof(dwBuffer);

            auto res = RegGetValueW(
               HKEY_CURRENT_USER,
               L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
               L"AppsUseLightTheme",
               RRF_RT_REG_DWORD, // expected value type
               nullptr,
               &dwBuffer,
               &dwSize);

            if (res != ERROR_SUCCESS)
            {

               throw ::exception(error_failed);

            }

            return dwBuffer != FALSE;
#endif

         }


         bool window::on_window_procedure(::lresult & lresult, ::u32 message, ::wparam wparam, ::lparam lparam)
         {

            if (::windows::window::on_window_procedure(lresult, message, wparam, lparam))
            {

               return true;

            }

            switch (message)
            {
                  case WM_COMMAND:
            {
               /* ::pointer < ::windows::micro::user > pnanouser = system()->acme_windowing();

                LRESULT lresult = 0;

                if (pnanouser->_on_command(lresult, hwnd, wparam, lparam))
                {

                   return lresult;

                }*/

               auto hwnd = ::as_HWND(this->operating_system_window());

               lresult= DefWindowProc(hwnd, message, wparam, lparam);
               return true;

            }
            case WM_SYSCOMMAND:
            {

               auto hwnd = ::as_HWND(this->operating_system_window());

               lresult= DefWindowProc(hwnd, message, wparam, lparam);
               return true;

            }
            break;
               case WM_CLOSE:
            {
               //DestroyWindow(hwnd);

               ::cast < ::micro::elemental > pelemental = m_pacmeuserinteraction;

               if (pelemental)
               {

                  pelemental->on_click(e_dialog_result_cancel, nullptr);

               }

            }
            //return return false;
            break;
            case WM_NCDESTROY:
               break;
               //case WM_INITMENU:
               //   {
               //   ::pointer < ::windows::micro::user > pnanouser = system()->acme_windowing();

               //   LRESULT lresult = 0;

               //   if (pnanouser->_on_default_system_menu_init_menu(lresult, hwnd, m_hmenuSystem, wparam))
               //   {

               //      return lresult;

               //   }

               //   }
               //   break;
            case WM_DESTROY:
            {
               //PostQuitMessage(0);
               //system()->acme_windowing()->m_windowmap.erase(this->operating_system_window());
               system()->acme_windowing()->erase_window(this); 
               break;
            }
            case WM_CHAR:
            {

               ::cast < ::micro::elemental > pelemental = m_pacmeuserinteraction;

               if (pelemental)
               {

                  pelemental->on_char((::i32)wparam);

               }
               lresult = 0;
               return true;
            }
            break;
            case WM_LBUTTONDOWN:
            {

               auto pmouse = create_newø < ::user::mouse >();

               pmouse->m_pointHost = lparam.point();

               pmouse->m_pointAbsolute = client_to_screen(lparam.point());

               ::cast < ::micro::elemental > pelemental = m_pacmeuserinteraction;

               if (pelemental)
               {

                  pelemental->fore_on_left_button_down(pmouse);

               }

               if (!pmouse->m_bRet)
               {


                  if (pelemental)
                  {

                     pelemental->back_on_left_button_down(pmouse);

                  }

               }

            }
            break;
            case WM_MOUSELEAVE:
            {

               //::cast < ::micro::elemental > pelemental = m_pacmeuserinteraction;

               //if (pelemental)
               {

                 // pelemental->on_mouse_leave();

                  on_mouse_leave();

                  //m_bMouseOn = false;

               }


            }
            break;
            case WM_NCMOUSEMOVE:
            {

               debug() << "WM_NCMOUSEMOVE";

            }
               break;
            case WM_MOUSEMOVE:
            {

               on_window_mouse_move(lparam.point(), client_to_screen(lparam.point()));

            }
            break;
            case WM_LBUTTONUP:
            {

               auto pmouse = create_newø < ::user::mouse >();

               pmouse->m_pointHost = lparam.point();

               pmouse->m_pointAbsolute = client_to_screen(lparam.point());

               ::cast < ::micro::elemental > pelemental = m_pacmeuserinteraction;

               if (pelemental)
               {

                  pelemental->fore_on_left_button_up(pmouse);

               }

               if (!pmouse->m_bRet)
               {


                  if (pelemental)
                  {

                     pelemental->back_on_left_button_up(pmouse);

                  }

               }


            }
            break;
            case WM_RBUTTONDOWN:
            {

               auto pmouse = create_newø < ::user::mouse >();

               pmouse->m_pointHost = lparam.point();

               pmouse->m_pointAbsolute = client_to_screen(lparam.point());

               ::cast < ::micro::elemental > pelemental = m_pacmeuserinteraction;

               if (pelemental)
               {

                  pelemental->fore_on_right_button_down(pmouse);

               }

               if (!pmouse->m_bRet)
               {


                  if (pelemental)
                  {

                     pelemental->back_on_right_button_down(pmouse);

                  }

               }


            }
            break;
            case WM_RBUTTONUP:
            {

               auto pmouse = create_newø < ::user::mouse >();

               pmouse->m_pointHost = lparam.point();

               pmouse->m_pointAbsolute = client_to_screen(lparam.point());

               ::cast < ::micro::elemental > pelemental = m_pacmeuserinteraction;

               if (pelemental)
               {

                  pelemental->fore_on_right_button_up(pmouse);

               }

               if (!pmouse->m_bRet)
               {


                  if (pelemental)
                  {

                     pelemental->back_on_right_button_up(pmouse);

                  }

               }


            }
            break;
            case WM_ERASEBKGND:
            {
               lresult = 1;
               return true;
            }
               case WM_MOUSEACTIVATE:
               {
                  //lresult= MA_ACTIVATE;
                  //return true;
               }
                  break;
            case WM_PAINT:
            {

               if (m_pacmeuserinteraction && m_pacmeuserinteraction->m_bNanoPaint)
               {
                  PAINTSTRUCT paintstruct{};

                  auto hwnd = ::as_HWND(this->operating_system_window());

                  HDC hdcWindow = BeginPaint(hwnd, &paintstruct);

                  if (is_translucent())
                  {

                     EndPaint(hwnd, &paintstruct);

                     _update_layered_window();

                     lresult = 0;

                     return true;

                  }

                  HDC hdc = ::CreateCompatibleDC(hdcWindow);

                  ::i32_rectangle rectangleX;

                  ::GetClientRect(hwnd, (LPRECT)&rectangleX);

                  HBITMAP hbitmap = ::CreateCompatibleBitmap(hdcWindow, rectangleX.width(), rectangleX.height());

                  HGDIOBJ hbitmapOld = ::SelectObject(hdc, hbitmap);

                  _draw(hdc);


                  ::BitBlt(hdcWindow, 0, 0, rectangleX.width(), rectangleX.height(),
                     hdc, 0, 0, SRCCOPY);

                  hbitmapOld = ::SelectObject(hdc, hbitmapOld);

                  ::DeleteObject(hbitmap);

                  ::DeleteDC(hdc);
                  EndPaint(hwnd, &paintstruct);
                  lresult = 0;
                  return true;
               }
            }
               break;
               case WM_NCACTIVATE:
            {

               break;

               // auto hwnd = ::as_HWND(this->operating_system_window());
               //
               // lresult = DefWindowProc(hwnd, message, wparam, lparam);
               // m_bNcActive = wparam != 0;
               // redraw();
               //
               // return true;

            }
            case WM_ACTIVATE:
            {

               break;

               // if (wparam > 0)
               // {
               //
               //    auto hwnd = ::as_HWND(this->operating_system_window());
               //
               //    ::SetFocus(hwnd);
               //
               // }
               //
               //    lresult = 0;
               //    return true;
               //
            }
            case WM_FONTCHANGE:
            {

               redraw();

            }
            break;
               case WM_MOVE:
               {

                  on_window_position(lparam.point());

               }
                  break;
               case WM_SIZE:
               {

                  on_window_size(lparam.size());

               }
                  break;
               case WM_SETFOCUS:
               {

                  on_window_set_focus();

               }
                  break;
               case WM_SETTINGCHANGE:
            {

               string strLparamString;

               if (wparam == 0)
               {

                  strLparamString = (const WCHAR *)(LPARAM(lparam));

               }

               if (strLparamString == "ImmersiveColorSet")
               {

                  // System message-only windows do not receive this broadcast.
                  system()->acme_windowing()->fetch_system_background_color();

               }
               else if (wparam == SPI_SETWORKAREA)
               {

                  redraw();

               }

            }
            break;

            default:
                  break;
            //{
            //
            //    auto hwnd = ::as_HWND(this->operating_system_window());
            //
            //    return DefWindowProc(hwnd, message, wparam, lparam);
            //
            // }

            };

            return false;

         }


         void window::on_window_show(bool bShow, int iStatus)
         {
        
            if (m_pacmeuserinteraction)
            {

               m_pacmeuserinteraction->on_window_show(bShow, iStatus);

            }


         }

         //
         //
         //HINSTANCE nano_message_box_hinstance()
         //{
         //
         //   HINSTANCE hinstanceWndProc = (HINSTANCE) ::GetModuleHandleA("acme.dll");
         //
         //   if (hinstanceWndProc == nullptr)
         //   {
         //
         //      hinstanceWndProc = (HINSTANCE)::GetModuleHandleA(NULL);
         //
         //   }
         //
         //   return hinstanceWndProc;
         //
         //}

         //
         //void register_nano_window_class()
         //{
         //
         //   if (g_bNanoWindowClassRegistered)
         //   {
         //
         //      return;
         //
         //   }
         //
         //   auto hinstanceWndProc = nano_message_box_hinstance();
         //
         //   WNDCLASSEX wndclassex;
         //
         //   //Step 1: Registering the Window Class
         //   wndclassex.cbSize = sizeof(WNDCLASSEX);
         //   wndclassex.style = 0;
         //   wndclassex.lpfnWndProc = &message_box_window_procedure;
         //   wndclassex.cbClsExtra = 0;
         //   wndclassex.cbWndExtra = 0;
         //   wndclassex.hInstance = hinstanceWndProc;
         //   wndclassex.hIcon = LoadIcon(NULL, IDI_APPLICATION);
         //   wndclassex.hCursor = LoadCursor(NULL, IDC_ARROW);
         //   wndclassex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
         //   wndclassex.lpszMenuName = NULL;
         //   wndclassex.lpszClassName = _T(NANO_MESSAGE_BOX_WINDOW_CLASS);
         //   wndclassex.hIconSm = LoadIcon(NULL, IDI_APPLICATION);
         //
         //   if (!RegisterClassEx(&wndclassex))
         //   {
         //
         //      throw ::exception(error_failed, "Failed to register nano message box window class.");
         //
         //   }
         //
         //   g_bNanoWindowClassRegistered = true;
         //
         //}
         //

               ::operating_system::window window::operating_system_window() const {
                  return m_windowswindow.as_operating_system_window(); 
               }

         //void window::show_window()
         //{

         //   main_send([this]()
         //      {

         //         auto hwnd = ::as_HWND(this->operating_system_window());

         //         if (!::IsWindow(hwnd))
         //         {

         //            create_window();

         //         }

         //         DWORD dwPid;
         //         HWND hwndForeground = ::GetForegroundWindow();
         //         DWORD dwThread = GetWindowThreadProcessId(
         //            hwndForeground,
         //            &dwPid
         //         );
         //         auto dwCurrentPid = GetCurrentProcessId();
         //         warning() << "dwThread = " << dwThread;
         //         warning() << "hwndForeground = " << (iptr) hwndForeground;
         //         warning() << "hwnd         = " << (iptr) hwnd;
         //         warning() << "dwPid          = " << dwPid;
         //         warning() << "dwCurrentPid   = " << dwCurrentPid;


         //         if(dwThread && hwndForeground != hwnd && dwPid == dwCurrentPid)
         //         { 

         //            ::ShowWindow(hwnd, SW_SHOWNOACTIVATE);

         //            warning() << "ShowWindow  SW_SHOWNOACTIVATE at thread " << ::GetCurrentThreadId();

         //            win32_post(hwndForeground, [this]()
         //               {

         //                  warning() << "Before SetForegroundWindow  At thread " << ::GetCurrentThreadId();

         //                  auto hwnd = ::as_HWND(this->operating_system_window());

         //                  ::SetForegroundWindow(hwnd);

         //                  warning() << "SetForegroundWindow  At thread " << ::GetCurrentThreadId();

         //                  win32_post(hwnd, [this]()
         //                     {

         //                        warning() << "SetActiveWindow  At thread " << ::GetCurrentThreadId();

         //                        auto hwnd = ::as_HWND(this->operating_system_window());

         //                        ::SetActiveWindow(hwnd);

         //                        ::SetFocus(hwnd);

         //                        ::UpdateWindow(hwnd);

         //                        ::BringWindowToTop(hwnd);

         //                        debug() << "Show window";

         //                     });

         //               });


         //         }
         //         else
         //         {
         //            ::SetForegroundWindow(hwnd);

         //            ::ShowWindow(hwnd, SW_SHOW);

         //            ::UpdateWindow(hwnd);

         //            ::BringWindowToTop(hwnd);
         //         }


         //   });

         //}


         //void window::hide_window()
         //{

         //   user_send([this]()
         //   {

         //      auto hwnd = ::as_HWND(this->operating_system_window());

         //      if (::IsWindow(hwnd))
         //      {

         //         ::ShowWindow(hwnd, SW_HIDE);

         //      }

         //   });

         //}

         //void window::add_child(::micro::child* pchild)
         //{

         //   m_pacmeuserinteraction->add_child(pchild);

         //}


         void window::redraw()
         {

            if (is_translucent())
            {

               post_redraw();

               return;

            }

            auto hwnd = ::as_HWND(this->operating_system_window());

            ::RedrawWindow(hwnd, nullptr, nullptr, RDW_UPDATENOW | RDW_INVALIDATE);

         }


         void window::post_redraw(bool bAscendants)
         {

            if (is_translucent())
            {

               if (::InterlockedCompareExchange(&m_lLayeredRedrawPosted, 1, 0) == 0)
               {

                  user_post([this]()
                  {

                     ::InterlockedExchange(&m_lLayeredRedrawPosted, 0);

                     _update_layered_window();

                  });

               }

               return;

            }

            auto hwnd = ::as_HWND(this->operating_system_window());

            InvalidateRect(hwnd, nullptr, FALSE);

         }


         void window::window_invalidate_rect(const i32_rectangle *prectangle, bool bErase)
         {

            if (is_translucent())
            {

               post_redraw();

               return;

            }

            ::windows::window::window_invalidate_rect(prectangle, bErase);

         }

         void window::update_window()
         {

            if (is_translucent())
            {

               post_redraw();

               return;

            }

            ::windows::window::update_window();

         }


         void window::dump_operating_system_child_window_hierarchy()
         {

            ::windows::window::dump_operating_system_child_window_hierarchy();

         }


         bool window::_is_window()
         {
            
            auto hwnd = ::as_HWND(this->operating_system_window());

            return ::IsWindow(hwnd);

         }


         ::i32_point window::client_to_screen(const ::i32_point & point)
         {

            POINT p{ point.x, point.y };

            auto hwnd = ::as_HWND(this->operating_system_window());

            ::ClientToScreen(hwnd, &p);

            return { p.x, p.y };

         }


         //void window::_destroy_window()
         //{
         //
         //}


         void window::destroy()
         {

            ::acme::windowing::window::destroy();
            ::windows::window::destroy();
            //user_post([this]()
            //   {

            //      //::ShowWindow(hwnd, SW_HIDE);

            //      ::DestroyWindow(hwnd);

            //      system()->acme_windowing()->process_messages();

            //   });

         }


         //
         //LRESULT window::window_procedure(UINT message, WPARAM wparam, LPARAM lparam)
         //{
         //   switch (message)
         //   {
         //   case WM_CLOSE:
         //      DestroyWindow(hwnd);
         //      break;
         //   case WM_DESTROY:
         //      PostQuitMessage(0);
         //      break;
         //   case WM_CREATE:
         //   {
         //      update_drawing_objects();
         //   }
         //   break;
         //   case WM_LBUTTONDOWN:
         //      on_left_button_down(lparam_int_x(lparam), lparam_int_y(lparam));
         //      break;
         //   case WM_LBUTTONUP:
         //   {
         //      on_left_button_up(lparam_int_x(lparam), lparam_int_y(lparam));
         //   }
         //
         //   break;
         //   case WM_PAINT:
         //   {
         //      PAINTSTRUCT paintstruct{};
         //      HDC hdc = BeginPaint(hwnd, &paintstruct);
         //      draw(hdc);
         //      EndPaint(hwnd, &paintstruct);
         //   }
         //   break;
         //   default:
         //      return DefWindowProc(hwnd, message, wparam, lparam);
         //   }
         //   return 0;
         //}


         //void window::on_click(const ::payload& payloadParam, ::user::mouse* pmouse)
         //{

         //   auto payload = payloadParam;

         //   //fork([this, atom, pmouse]()
         //      //{

         //   m_pacmeuserinteraction->on_click(payload, pmouse);

         //   //}, { pmouse });

         //}


         //void window::on_right_click(const ::payload& payloadParam, ::user::mouse* pmouse)
         //{

         //   auto payload = payloadParam;

         //   //fork([this, atom, pmouse]()
         //     // {

         //   m_pacmeuserinteraction->on_right_click(payload, pmouse);

         //   //}, {pmouse});


         //}


         void window::set_position(const ::i32_point & point)
         {

            auto pacmeuserinteractionOwner = owner_interaction();

            HWND hwndParent = nullptr;

            if (pacmeuserinteractionOwner)
            {

               ::cast < ::win32::acme::windowing::window > pwindowOwner = pacmeuserinteractionOwner->m_pacmewindowingwindow;

               hwndParent = (HWND) pwindowOwner->_HWND();

            }

            ::cast < ::acme::user::frame_interaction > pframeinteraction = m_pacmeuserinteraction;

            DWORD dwFlags = SWP_NOSIZE;

            if (pframeinteraction && pframeinteraction->m_bTopMost)
            {

               hwndParent = HWND_TOPMOST;

            }
            else if (!hwndParent)
            {

               dwFlags |= SWP_NOZORDER;

            }

            auto hwnd = ::as_HWND(this->operating_system_window());

            ::SetWindowPos(hwnd, hwndParent, point.x, point.y, 0, 0, dwFlags);

         }


         //::i32_point window::try_absolute_mouse_position(const ::i32_point& point)
         //{

         //   return point;

         //}


         //::i32_rectangle window::get_client_rectangle()
         //{

         //   ::i32_rectangle rectangle;

         //   ::GetClientRect(hwnd, (LPRECT)&rectangle);

         //   return rectangle;

         //}


         i32_rectangle window::get_window_rectangle()
         {

            ::i32_rectangle rectangle;

            auto hwnd = ::as_HWND(this->operating_system_window());

            ::GetWindowRect(hwnd, (LPRECT)&rectangle);

            return rectangle;

         }


         //void window::set_mouse_capture()
         //{

         //   SetCapture(hwnd);

         //}


         //bool window::has_mouse_capture()
         //{

         //   return ::GetCapture() == hwnd;

         //}


         void window::release_mouse_capture()
         {

            ReleaseCapture();

         }


         void window::set_cursor(enum_cursor ecursor)
         {

            if (ecursor == e_cursor_move)
            {

               ::SetCursor(::LoadCursor(NULL, IDC_SIZEALL));

            }

         }


         void window::main_send(const ::procedure& procedure)
         {

            if (m_ptask)
            {

               m_ptask->send(procedure);

            }
            else
            {

               auto pacmewindowing = ::system()->acme_windowing();

               if (pacmewindowing)
               {

                  pacmewindowing->main_send(procedure);

                  return;

               }

               ::acme::windowing::window::main_send(procedure);

            }

         }


         void window::main_post(const ::procedure& procedure)
         {

            if (m_ptask)
            {

               m_ptask->post(procedure);

            }
            else
            {

               auto pacmewindowing = ::system()->acme_windowing();

               if (pacmewindowing)
               {

                  pacmewindowing->main_post(procedure);

                  return;

               }

               ::acme::windowing::window::main_post(procedure);

            }

         }


         void window::user_post(const ::procedure & procedure)
         {

            if (m_ptask)
            {

               m_ptask->post(procedure);

            }
            else
            {

               auto pacmewindowing = ::system()->acme_windowing();

               if (pacmewindowing)
               {

                  pacmewindowing->user_post(procedure);

                  return;

               }

               ::acme::windowing::window::user_post(procedure);

            }

         }


         void window::implementation_message_loop_step()
         {

            _c_simple_message_loop_step();

         }


         void window::defer_show_system_menu(::user::mouse * pmouse)
         {

            //::pointer < ::windows::micro::user > pnanouser = system()->acme_windowing();

            //pnanouser->_defer_show_system_menu(hwnd, &m_hmenuSystem, pointAbsolute);

            _defer_show_system_menu(pmouse);


         }


         void process_messages(bool bWait)
         {

            auto strThreadName = ::task_get_name();

            //auto pmessagebox = m_pacmeuserinteraction.cast < ::micro::message_box >();

            //::string strAbbreviation("window");

            //if (strType.contains("message_box"))
            //if (pmessagebox)
            //{
               //auto pmessagebox = m_pacmeuserinteraction.cast<nano::me
               /// @brief ////////123456789012345
               //strAbbreviation = "msgbx:" + pmessagebox->m_strMessage.left(20);

              // strAbbreviation = "msgbx:" + pmessagebox->m_strMessage;

            //}

            //scoped_task_name scopedtaskname(strAbbreviation);

            //::task_set_name("nanownd");

            MSG msg;

            while (bWait ? (::GetMessage(&msg, NULL, 0, 0) > 0) :
               (::PeekMessage(&msg, NULL, 0, 0, TRUE)))
            {

               TranslateMessage(&msg);

               DispatchMessage(&msg);

            }

         }


         void window::set_mouse_capture()
         {

            auto hwnd = ::as_HWND(this->operating_system_window());

            HWND hwndPreviouslyCapturedIfAny = ::SetCapture(hwnd);

            HWND hwndGet = ::GetCapture();

            if (hwndGet != hwnd && hwndGet != nullptr)
            {

               //return ::error_failed;

               throw ::exception(error_failed);

            }

         }


         bool window::has_mouse_capture()
         {

            itask itask = get_itask();

            HWND hwndCapture = ::windows::get_mouse_capture(itask);

            auto hwnd = ::as_HWND(this->operating_system_window());

            if (hwndCapture == hwnd)
            {

               return true;

            }

            return false;

         }


         void window::get_os_window_handle(void * p, ::i32 iSize)
         {

            if (iSize != sizeof(::windows::os_window_handle))
            {

               throw ::exception(error_bad_argument);

            }

            auto poswindowhandle = (::windows::os_window_handle *)p;

            auto hwnd = ::as_HWND(this->operating_system_window());

            poswindowhandle->m_hwnd = hwnd;

         }


         



      } // namespace windowing


   } // namespace acme


} // namespace win32



