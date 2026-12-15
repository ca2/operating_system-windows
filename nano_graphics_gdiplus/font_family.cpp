// Created by camilo on 2026-06-08 03:43 <3ThomasBorregaardSørensen!! Mummi!! Bilbo!!
#include "platform.h"
#include "font_family.h"


namespace nano_graphics_gdiplus
{


   font_family::font_family() { m_efont = e_font_none; }


   font_family::~font_family() {}


   void font_family::create_font_family(enum_font efont)
   {

      ::nano::graphics::font_family::create_font_family(efont);

      _create_font_family();

      
   }


   void font_family::create_font_family_with_name(const ::scoped_string &scopedstrFamilyName)
   {

      ::nano::graphics::font_family::create_font_family_with_name(scopedstrFamilyName);

      _create_font_family();

   }


   void font_family::_create_font_family()
   {

      ::string strFontFamilyName = get_font_family_name();

      ::wstring wstrFontFamilyName(strFontFamilyName);

      m_pgdiplusfontfamily = ::as_pointer(new ::Gdiplus::FontFamily(wstrFontFamilyName));
      if (m_pgdiplusfontfamily->GetLastStatus() != ::Gdiplus::Ok)
      {
         if (m_efont == e_font_monospace
            || m_efont == e_font_monospace_ui
            || m_efont == e_font_monospace_ex
            || m_efont == e_font_monospace_fx)
         {
            m_pgdiplusfontfamily = ::as_pointer(new ::Gdiplus::FontFamily(L"Consolas"));
            if (m_pgdiplusfontfamily->GetLastStatus() != ::Gdiplus::Ok)
            {
               m_pgdiplusfontfamily = ::as_pointer(new ::Gdiplus::FontFamily(L"Courier New"));
            }
            if (m_pgdiplusfontfamily->GetLastStatus() != ::Gdiplus::Ok)
            {
               m_pgdiplusfontfamily = ::as_pointer(Gdiplus::FontFamily::GenericMonospace()->Clone());
            }
         }
#if defined(__REACTOS__)
         else
         {
            m_pgdiplusfontfamily = ::as_pointer(new ::Gdiplus::FontFamily(L"Tahoma"));
         }
#endif
      }
      

   }


} // namespace nano_graphics_gdiplus










