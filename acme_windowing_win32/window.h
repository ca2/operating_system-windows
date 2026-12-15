// Created by camilo on 2021-01-21 05:05 PM <3ThomasBorregaardSorensen
#pragma once


#include "acme/windowing/window.h"
//#include "acme/windowing/window_base.h"
#include "acme/operating_system/windows/window.h"
#undef USUAL_OPERATING_SYSTEM_SUPPRESSIONS
#include "acme/_operating_system.h"


namespace win32
{


   namespace acme
   {


      namespace windowing
      {


         class CLASS_DECL_ACME_WINDOWING_WIN32 window :
            virtual public ::windows::window
         {
         public:


            

            ::u8 m_uOpacity = 255;
            //HDC m_hdcScreen = nullptr;
            bool m_bNcActive;
            volatile LONG m_lLayeredRedrawPosted = 0;
            //CreatableFromBase(window, ::micro::window_implementation);
            //bool m_bSizeMoveMode;
            //HWND m_hwnd;
            //HMENU m_hmenuSystem;
            //bool m_bDestroy;
      //      HFONT m_hfont;
      //      color32_t m_crText;
      //      color32_t m_crFocus;
      //      color32_t m_crWindow;
      //      string m_strTitle;
      //      bool m_bNcActive;

      //      i32_rectangle m_rectangle;
      //      i32_rectangle m_rectangleX;
      //
      //      pointer_array < ::micro::child > m_childa;
      //      ::atom m_atomLeftButtonDown;
      //      ::atom m_atomLeftButtonUp;
      //      //::atom                             m_atomResult;
      //      ::pointer<::micro::child>m_pchildFocus;
            ::task_pointer       m_ptask;

            ::pointer < ::nano::graphics::context > m_pnanodevice;

            window();

            ~window() override;



            virtual iptr _get_style() const;
            virtual iptr _get_ex_style() const;
            virtual bool _set_style(iptr iStyle);
            virtual bool _set_ex_style(iptr iExStyle);
            virtual bool _modify_style(iptr dwRemove, iptr dwAdd, ::u32 nFlags = 0);
            virtual bool _modify_ex_style(iptr dwRemove, iptr dwAdd, ::u32 nFlags = 0);
            virtual iptr _get_window_long_ptr(::i32 iIndex) const;
            virtual bool _set_window_long_ptr(::i32 iIndex, ::iptr iLong);


            void create_window(::enum_parallelization eparallelization) override;

            void _create_window() override;

            void destroy_window() override;

            //void show_window() override;

            //void hide_window() override;

            virtual void _draw(HDC hdc);
            virtual void _update_layered_window();

            void set_translucent(bool bTranslucent) override;

            void display(::e_display edisplay, const ::user::activation &useractivation) override; 

            //void * __win32_HWND() override;

            //void on_draw(::nano::graphics::context * pnanodevice) override;

            //void on_char(::i32 iChar) override;

            //bool is_active() override;

            //virtual void draw_children(::nano::graphics::context * pnanodevice);

            //void delete_drawing_objects() override;

            //bool get_dark_mode() override;

            //void create_drawing_objects() override;

            //void update_drawing_objects() override;

            //::micro::child * on_hit_test(const ::i32_point & point, ::user::e_zorder ezorder) override;

            //void add_child(::micro::child* pchild) override;

            //::payload get_result() override;

            //void on_mouse_move(::user::mouse* pmouse) override;

            //void on_left_button_down(::user::mouse* pmouse) override;

            //void on_left_button_up(::user::mouse* pmouse) override;

            //void on_click(const ::payload& payload, ::user::mouse* pmouse) override;

            //void on_right_button_down(::user::mouse* pmouse) override;

            //void on_right_button_up(::user::mouse* pmouse) override;

            //void on_right_click(const ::payload& payload, ::user::mouse* pmouse) override;

            bool on_window_procedure(::lresult & lresult, ::u32 message, ::wparam wparam, ::lparam lparam) override;


            void on_window_show(bool bShow, int iDetail);

            //virtual LRESULT window_procedure(::u32 message, wparam wparam, lparam lparam);

            void set_position(const ::i32_point& point) override;

            //void _destroy_window();

            void destroy() override;

            void redraw() override;


            void post_redraw(bool bAscendants = false) override;


            void window_invalidate_rect(const i32_rectangle *prectangle, bool bErase) override;
            void update_window() override;
            void dump_operating_system_child_window_hierarchy() override;

            bool _is_window() override;

            
            ::i32_point client_to_screen(const ::i32_point & point);


            //::i32_point try_absolute_mouse_position(const ::i32_point& point) override;

            ::operating_system::window operating_system_window() const override;

            //void get_client_rectangle(::i32_rectangle& rectangle) override;

            ::i32_rectangle get_window_rectangle() override;

            void set_mouse_capture() override;

            bool has_mouse_capture() override;

            void release_mouse_capture() override;

            void set_cursor(enum_cursor ecursor) override;

            static bool _is_light_theme();


            //::i32_size get_main_screen_size() override;

            void main_send(const ::procedure& procedure) override;
            void main_post(const ::procedure& procedure) override;

            void user_post(const ::procedure& procedure) override;


            virtual void implementation_message_loop_step();

            void defer_show_system_menu(::user::mouse * pmouse) override;


            /// ::user::prototype_impl


            using ::acme::windowing::window::set_mouse_capture;

            //void set_mouse_capture() override;

            //bool has_mouse_capture() override;
            void get_os_window_handle(void *p, ::i32 iSize) override;


         };


         //CLASS_DECL_ACME void process_messages(bool bWait = false);


      } // namespace windowing

      
   } // namespace acme


} // namespace win32



