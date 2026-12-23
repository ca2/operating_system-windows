#include "platform.h"
#undef USUAL_OPERATING_SYSTEM_SUPPRESSIONS
#include "shell.h"
#include "icon.h"
#include "windowing.h"
#include "system_interaction.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/path_system.h"
#include "acme/filesystem/filesystem/link.h"
#include "acme/parallelization/synchronous_lock.h"
#include "acme/prototype/geometry2d/_collection.h"
#include "acme/prototype/string/international.h"
#include "acme/filesystem/filesystem/directory_context.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "aura/graphics/draw2d/domain.h"
#include "aura/graphics/draw2d/draw2d.h"
#include "aura/graphics/image/context.h"
#include "aura/graphics/image/drawing.h"
#include "aura/graphics/image/list.h"
#include "aura/graphics/image/icon.h"
#include "aura/platform/context.h"
#include "aura/platform/session.h"
#include "aura/platform/system.h"
#include "aura/user/user/user.h"
#include "acme_windows/known_folder_struct.h"
#include "aura_windows/node.h"


#include "acme/_operating_system.h"


#include <thumbcache.h>
#include <chrono>

bool IsDibSection(HBITMAP bmp)
{

   bool Result = true; //assume that it is a DIBSECTION.

   DIBSECTION ds; //initialize everything to zeros
   //::i32 res ;

   //Try to decode hbitmap as a DIBSECTION
   ::i32 res = GetObject(bmp, sizeof(ds), &ds);
   if (res == 0)
      return false;

   //If the bitmap actually was a BITMAP (and not a DIBSECTION), 
   //then BitmapInfoHeader values will remain zeros
   if ((ds.dsBmih.biSize == 0)
      && (ds.dsBmih.biWidth == 0)
      && (ds.dsBmih.biHeight == 0)
      && (ds.dsBmih.biPlanes == 0)
      && (ds.dsBmih.biBitCount == 0)
      && (ds.dsBmih.biCompression == 0)
      && (ds.dsBmih.biSizeImage == 0)
      && (ds.dsBmih.biXPelsPerMeter == 0)
      && (ds.dsBmih.biYPelsPerMeter == 0)
      && (ds.dsBmih.biClrUsed == 0)
      && (ds.dsBmih.biClrImportant == 0))
   {
      Result = false; //it's not a dibsection

   }
   return Result;
}
//::pointer<::image>create_image_from_hbitmap1(HBITMAP hbitmap)
//{
//   //comptr < IKnownFolder > get_known_folder(const ::scoped_string & scopedstrPath);
//
//
//   
//
//   BITMAP bitmap = {};
//
//   ::GetObject(hbitmap, sizeof(bitmap), &bitmap);
//
//   ::i32 w = bitmap.bmWidth;
//   ::i32 h = bitmap.bmHeight;
//
//   //   HDC hMemDC;
//   ::u32 dwWidth, dwHeight;
//   BITMAPV5HEADER bi;
//   // HBITMAP hOldBitmap;
//   HBITMAP hBitmap;
//   void * pBits;
//
//   hcursor hAlphaCursor = nullptr;
//
//   dwWidth = pimage->width();  // width of the Bitmap V5 Dib bitmap
//   dwHeight = pimage->height();  // height of the Bitmap V5 Dib bitmap
//
//   ZeroMemory(&bi, sizeof(BITMAPV5HEADER));
//   bi.bV5Size = sizeof(BITMAPV5HEADER);
//   bi.bV5Width = dwWidth;
//   bi.bV5Height = -(::i32)dwHeight;
//   bi.bV5Planes = 1;
//   bi.bV5BitCount = 32;
//   bi.bV5Compression = BI_BITFIELDS;
//   // The following mask specification specifies a supported 32 BPP
//   // alpha format for Windows XP.
//   bi.bV5RedMask = 0x00FF0000;
//   bi.bV5GreenMask = 0x0000FF00;
//   bi.bV5BlueMask = 0x000000FF;
//   bi.bV5AlphaMask = 0xFF000000;
//
//   ::i32 iStride = w * 4;
//
//   HDC hdc;
//   hdc = GetDC(nullptr);
//
//   // Create the DIB section with an alpha channel.
//   hBitmap = CreateDIBSection(hdc, (BITMAPINFO *)&bi, DIB_RGB_COLORS, (void **)&pBits, nullptr, (::u32)0);
//
//
//   HDC sourceHdc = ::CreateCompatibleDC(hdc);
//   auto hOld  =::SelectObject(sourceHdc, hbitmap);
//
//   // This pixel has partial transparency, but ::GetPixel returns just RGB.
//   ::color::color c = ::GetPixel(sourceHdc, 20, 20);
//
//   // Draw the bitmap to hdcDraw
//   BLENDFUNCTION bf1;
//   bf1.BlendOp = AC_SRC_OVER;
//   bf1.BlendFlags = 0;
//   bf1.SourceConstantAlpha = 0xff;
//   bf1.AlphaFormat = AC_SRC_ALPHA;
//   ::AlphaBlend(hdc, 0, 0, w, h, sourceHdc, 0, 0, w, h, bf1);
//
//   ::SelectObject(sourceHdc, hOld);
//   ::DeleteDC(sourceHdc);
//
//   //hMemDC = create_compatible_graphics(hdc);
//   ReleaseDC(nullptr, hdc);
//
//   // Draw something on the DIB section.
//   //hOldBitmap = (HBITMAP)set(hMemDC,hBitmap);
//   //PatBlt(hMemDC,0,0,dwWidth,dwHeight,WHITENESS);
//   //SetTextColor(hMemDC,rgb(0,0,0));
//   //SetBkMode(hMemDC,TRANSPARENT);
//   //text_out(hMemDC,0,9,"rgba",4);
//   //set(hMemDC,hOldBitmap);
//   //DeleteDC(hMemDC);
//
//   // Set the alpha values for each pixel in the cursor so that
//   // the complete cursor is semi-transparent.
//
//   ::i32 iStrideDst = dwWidth * sizeof(::image32_t);
//
//   ::copy_image32(pimage->get_data(), pimage->width(), pimage->height(), pimage->scan_size(), (const image32_t *) pBits, iStride);
//
//   return pimage;
//
//}

::image::image_pointer create_image_from_hbitmap(::particle * pparticle, HBITMAP hbitmap)
{


   bool bDibSection = IsDibSection(hbitmap);

   if (bDibSection)
   {
      DIBSECTION ds; //initialize everything to zeros
      ::GetObject(hbitmap, sizeof(ds), &ds);

      if (ds.dsBmih.biBitCount == 32
         && ds.dsBmih.biPlanes == 1
         && ds.dsBmih.biCompression == 0)
      {

         ::i32 w = ds.dsBmih.biWidth;
         ::i32 hSigned = ds.dsBmih.biHeight;
         ::i32 h = abs(hSigned);

         auto pBits = ds.dsBm.bmBits;

         ::i32 iStride = ds.dsBm.bmWidthBytes;

         if (iStride <= 0)
         {

            iStride = ((w * ds.dsBmih.biBitCount + 31) / 32) * 4;

         }

         if (w <= 0 || h <= 0 || !pBits || iStride <= 0)
         {

            return nullptr;

         }

         auto pimage = pparticle->image()->create_image({w, h}, pparticle->draw2d()->main_draw2d_domain());

         auto ppixmapImage = pimage->map();

         //if (hSigned > 0)
         //{

         //   // A positive DIB height stores the bottom scanline first.
         //   ppixmapImage->m_pimage32->y_swap_copy(
         //      pimage->size(),
         //      ppixmapImage->m_iScan,
         //      (const ::image32_t *)pBits,
         //      iStride);

         //}
         //else
         {
            ppixmapImage->m_bTopLeft = hSigned < 0;

            if (ppixmapImage->m_bTopLeft)
            {

               informationf("top-down");

            }
            else
            {

               informationf("bottom-up");

            }

            // A negative DIB height is already top-down, like a ca2 pixmap.
            ppixmapImage->m_pimage32->copy(
               pimage->size(),
               ppixmapImage->m_iScan,
               (const ::image32_t *)pBits,
               iStride);

         }

         return pimage;

      }

   }

   BITMAP bitmap = {};

   ::GetObject(hbitmap, sizeof(bitmap), &bitmap);

   auto pimage = pparticle->image()->create_image({ bitmap.bmWidth, bitmap.bmHeight }, pparticle->draw2d()->main_draw2d_domain());

   auto ppixmapImage = pimage->map();

   BITMAPINFO bitmapinfo = {};

   bitmapinfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
   bitmapinfo.bmiHeader.biWidth = pimage->width();
   bitmapinfo.bmiHeader.biHeight = -pimage->height();
   bitmapinfo.bmiHeader.biPlanes = 1;
   bitmapinfo.bmiHeader.biBitCount = 32;
   bitmapinfo.bmiHeader.biCompression = BI_RGB;
   bitmapinfo.bmiHeader.biSizeImage = (DWORD) (ppixmapImage->area() * sizeof(::color::color));
   //bitmapinfo.bmiHeader.biXPelsPerMeter;
   //bitmapinfo.bmiHeader.biYPelsPerMeter;
   //bitmapinfo.bmiHeader.biClrUsed;
   //bitmapinfo.bmiHeader.biClrImportant;
   
   HDC hdc = ::CreateCompatibleDC(NULL);


   if (!::GetDIBits(hdc, hbitmap, 0, bitmap.bmHeight, ppixmapImage->data(), &bitmapinfo, DIB_RGB_COLORS))
   {

      ::DeleteDC(hdc);

      return nullptr;

   }
   
   ::DeleteDC(hdc);



   return pimage;

}

//CLASS_DECL_AURA HICON ExtractResourceIcon(const ::scoped_string & scopedstrPath, ::i32 & cx, ::i32 & cy, ::i32 iIcon);


namespace windowing_win32
{


   shell::shell()
   {

      //m_iMaxThreadCount = maximum(4, ::get_processor_count());

      m_iMaxThreadCount = 1;

      defer_create_synchronization();

      m_iThread = 0;




   }


   shell::~shell()
   {

   }


   ::user::shell::_get_file_image_ * shell::new_get_file_image()
   {

      auto pgetfileimage = øraw_new _get_file_image_;

#if !defined(__REACTOS__)
      pgetfileimage->m_knownfoldermanager.CoCreateInstance(CLSID_KnownFolderManager);
#endif

      SHGetDesktopFolder(&pgetfileimage->m_pfolderDesktop);

      SHGetMalloc(&pgetfileimage->m_pmalloc);

#if defined(__MINGW32__)
      const GUID imageListId = {0x46eb5926, 0x582e, 0x4017,
         {0x9f, 0xdf, 0xe8, 0x99, 0x8d, 0xaa, 0x09, 0x50}};
#else
      const GUID &imageListId = IID_IImageList;
#endif
      SHGetImageList(SHIL_SMALL, imageListId, (void **)&pgetfileimage->m_pimagelistSmall);

      SHGetImageList(SHIL_LARGE, imageListId, (void **)&pgetfileimage->m_pimagelistLarge);

      SHGetImageList(SHIL_EXTRALARGE, imageListId, (void **)&pgetfileimage->m_pimagelistExtraLarge);

#if defined(__REACTOS__)
      pgetfileimage->m_pimagelistJumbo = pgetfileimage->m_pimagelistExtraLarge;
#else
      SHGetImageList(SHIL_JUMBO, imageListId, (void **)&pgetfileimage->m_pimagelistJumbo);
#endif

      return pgetfileimage;

   }


   //      ::i32 shell::thread::get_image_by_file_extension(oswindow image_key & imagekey, ::color::color colorBackground)
   //      {
   //
   //#ifdef WINDOWS_DESKTOP
   //
   //         return get_foo_image(imagekey, colorBackground);
   //
   //#else
   //
   //         return I32_MINIMUM;
   //
   //#endif // WINDOWS_DESKTOP
   //
   //      }

   
   bool shell::defer_set_thumbnail(::user::shell::_get_file_image_ & getfileimage)
   {

      if (m_bRequireHighQualityThumbnail)
      {

         bool bThumbnail = ::user::shell::defer_set_thumbnail(getfileimage);

         return bThumbnail;

      }

      auto bThumbnail = _defer_set_thumbnail_IThumbnailProvider((_get_file_image_ &)getfileimage);

      if (!bThumbnail)
      {

         bThumbnail = ::user::shell::defer_set_thumbnail(getfileimage);

      }

      return bThumbnail;

   }


   bool shell::_defer_set_thumbnail_IThumbnailProvider(_get_file_image_ & getfileimage)
   {
      
      comptr < IThumbnailHandlerFactory > pthumbnailhandlerfactory;

      HRESULT hrThumbnailHandlerFactory = getfileimage.m_pshellfolder.as(pthumbnailhandlerfactory);

      if (SUCCEEDED(hrThumbnailHandlerFactory) && pthumbnailhandlerfactory)
      {

         comptr < IThumbnailProvider > pthumbnailprovider;

         HRESULT hrGetThumbnailHandler = pthumbnailhandlerfactory->GetThumbnailHandler(
            getfileimage.m_itemidlistChild,
            nullptr,
            __uuidof(IThumbnailProvider), (void **)&pthumbnailprovider.m_p);

         if(SUCCEEDED(hrGetThumbnailHandler) && pthumbnailprovider)
         {

            getfileimage.m_iImage = _reserve_image(getfileimage.m_imagekey);

            if (getfileimage.m_iImage >= 0)
            {

               ::image::image_pointer pimageFirst;

               ::image::image_pointer pimage;

               for (auto i = m_iaSize.get_upper_bound(); i >= 0; i--)
               {

                  WTS_ALPHATYPE alphatype = {};

                  HBITMAP hbitmap = nullptr;

                  ::i32 iSize = m_iaSize[i];

                  HRESULT hrThumbnail = pthumbnailprovider->GetThumbnail(iSize, &hbitmap, &alphatype);


                  if (SUCCEEDED(hrThumbnail) && hbitmap != nullptr)
                  {

                     pimage = create_image_from_hbitmap(this, hbitmap);

                     ::DeleteObject(hbitmap);

                  }
                  else
                  {

                     comptr< IShellItemImageFactory> pfactory;

#if defined(__REACTOS__)
                     HRESULT hr = E_NOTIMPL; // Continue through the existing shell icon fallback.
#else
                     HRESULT hr = SHCreateItemFromIDList(getfileimage.m_itemidlist, IID_IShellItemImageFactory, (void **) &pfactory);
#endif

                     if(SUCCEEDED(hr))
                     {

                        ::i32 iSuccessCount = 0;

                        HBITMAP hbitmap = nullptr;

                        SIZE size = { iSize, iSize };

                        if (SUCCEEDED(pfactory->GetImage(size, 0, &hbitmap)))
                        {

                           pimage = create_image_from_hbitmap(this, hbitmap);

                           ::DeleteObject(hbitmap);


                        }
                           
                     }

                  }

                  if (!pimage)
                  {

                     if (!pimageFirst)
                     {

                        return false;

                     }

                     pimage = pimageFirst;

                  }
                  else
                  {

                     if (!pimageFirst)
                     {

                        pimageFirst = pimage;

                     }

                  }

                  ::image::image_source imagesource(pimage);

                  ::image::image_drawing_options imagedrawingoptions(::f64_rectangle(), ::image::e_placement_aspect_fit);

                  set_image(getfileimage.m_iImage, iSize, { imagedrawingoptions, imagesource }, draw2d_domain());

               }

               return true;

            }

         }

      }

      return false;

   }

      // returned image should be "Definitive" icon/pimage->
      // maybe fallback but not temporary
   bool shell::_internal_get_file_image(_get_file_image_ & getfileimage)
   {

      //_get_file_image_data_ getfileimage;

      //getfileimage.m_itemidlist = getfileimage.m_itemidlistParam;
      //comptr < IShellFolder> pshellfolder;

      //::itemidlist itemidlist(itemidlistParam);

      //::itemidlist itemidlistChild;

      //::itemidlist itemidlistFolder;

      ::string strChild;

      if (getfileimage.m_itemidlist.has_child())
      {

         getfileimage.m_itemidlistFolder = getfileimage.m_itemidlist.last_item_id_removed();

         getfileimage.m_itemidlistChild = getfileimage.m_itemidlist.last();

         getfileimage.m_pfolderDesktop->BindToObject(
            getfileimage.m_itemidlistFolder,
            nullptr,
            IID_IShellFolder, 
            (void **) &getfileimage.m_pshellfolder);

         if (getfileimage.m_pshellfolder && getfileimage.m_itemidlistChild.m_pidl)
         {

            STRRET strretChild;

            HRESULT hr = getfileimage.m_pshellfolder->GetDisplayNameOf(getfileimage.m_itemidlistChild, 0, &strretChild);

            if (SUCCEEDED(hr))
            {

               strChild = ::itemidlist::_display_name(strretChild, getfileimage.m_itemidlistChild);

               output_debug_string(strChild);

            }

         }

      }
      else
      {

         getfileimage.m_itemidlistChild = getfileimage.m_itemidlist;

      }

      getfileimage.m_iImage = I32_MINIMUM;

      if (would_set_thumbnail_for(getfileimage))
      {

         if (defer_set_thumbnail(getfileimage))
         {

            return true;

         }

      }



      ::i32 iType;

      switch (getfileimage.m_imagekey.m_eicon.m_eenum)
      {
      case e_icon_normal:
         iType = 0;
         break;
      case e_icon_open:
         iType = GIL_OPENICON;
         break;
      default:
         // unexpected icon type
         ASSERT(false);
         getfileimage.m_iImage = I32_MINIMUM;
         return false;
      }




      string strFileParam(getfileimage.m_imagekey.m_strPath);

      string strResource;

      WCHAR wszPath[_MAX_PATH * 6];

      //WCHAR szPath[_MAX_PATH * 6];

      HICON hicon16 = nullptr;

      HICON hicon48 = nullptr;

      HRESULT hrIconLocation = E_FAIL;

      HRESULT hrExtract = E_FAIL;

      HRESULT hrExtractIconUI = E_FAIL;

      HRESULT hrGetOverlayInfo = E_FAIL;

      HRESULT hrGetLocation = E_FAIL;

      string strExtra;

      string strPathEx;

      strPathEx = strFileParam;

      unicode_to_utf8(strExtra, getfileimage.m_wstrExtra);

      if (strExtra.length() > 0)
      {

         strPathEx += ":" + strExtra;

      }

      

      auto puser = session()->user();

      auto pnode = system()->node();

      ::pointer < windowing > pwindowing = system()->windowing();

      auto psysteminteraction = pwindowing->system_interaction();

      auto hwnd = ::as_HWND(psysteminteraction->operating_system_window());

      comptr < IExtractIconW > piextracticon;

      comptr< IShellItemImageFactory> pfactory;

      auto strPath = m_papplication->defer_process_path(getfileimage.m_imagekey.m_strPath);

      wstring wstrPath(strPath);

      if (getfileimage.m_imagekey.m_strPath.case_insensitive_ends(".sln"))
      {

         output_debug_string(".sln");

      }

      //auto psystem = system();


      comptr < IShellIcon > pshellicon;

      HRESULT hrShellIcon= getfileimage.m_pshellfolder.as(pshellicon);

      if (SUCCEEDED(hrShellIcon) && pshellicon)
      {

         ::i32 iIconIndex = -1;

         HRESULT hrGetIconOf = pshellicon->GetIconOf(getfileimage.m_itemidlistChild, 0, &iIconIndex);

         if (SUCCEEDED(hrGetIconOf))
         {

            getfileimage.m_imagekey.m_strPath = "::system";

            getfileimage.m_imagekey.m_iIcon = iIconIndex;

            if (contains_image(getfileimage.m_imagekey, getfileimage.m_iImage))
            {

               return true;
               //return getfileimage.m_iImage;

            }

            getfileimage.m_iImage = _reserve_image(getfileimage.m_imagekey);

            if(getfileimage.m_iImage >= 0)
            {

               add_system_icon(iIconIndex, getfileimage);

               //return getfileimage.m_iImage;

               return true;

            }

         }

      }



      //HRESULT hr = SHCreateItemFromIDList(itemidlist, IID_IShellItemImageFactory, (void **) &pfactory);

      //if(SUCCEEDED(hr))
      //{

      //   getfileimage.m_iImage = _reserve_image(imagekey);

      //   ::i32 iSuccessCount = 0;

      //   for (auto & iSize : m_iaSize)
      //   {

      //      HBITMAP hbitmap = nullptr;

      //      SIZE size = { iSize, iSize };

      //      if (SUCCEEDED(pfactory->GetImage(size, 0, &hbitmap)))
      //      {

      //         auto pimage = create_image_from_hbitmap(hbitmap);

      //         set_image(getfileimage.m_iImage, pimage, imagekey.m_cr);

      //         DeleteObject(hbitmap);

      //         iSuccessCount++;

      //      }

      //   }
      //      
      //   return getfileimage.m_iImage;

      //}

      comptr < IShellIconOverlayIdentifier > pioverlay;

      comptr < IExtractImage > piextractimage;

      HRESULT hrIconOverlay = E_FAIL;

      HRESULT hrExtractImage = E_FAIL;

      if (getfileimage.m_pshellfolder)
      {

         //hrIconOverlay = pshellfolder->GetUIObjectOf(
         //   hwnd,
         //   1,
         //   itemidlistChild,
         //   IID_IShellIconOverlayIdentifier,
         //   nullptr,
         //   (void **)&pioverlay);


         //if (pioverlay)
         //{

         //   ::i32 iIndex = 0;

         //   DWORD dwFlags = 0;

         //   if (SUCCEEDED(hrGetOverlayInfo = pioverlay->GetOverlayInfo(
         //      wszPath,
         //      sizeof(wszPath),
         //      &iIndex,
         //      &dwFlags)))
         //   {

         //      if (wcscmp(wszPath, L"*") == 0)
         //      {

         //         imagekey.m_iIcon = I32_MINIMUM;

         //         imagekey.set_extension(strFileParam);

         //         imagekey.m_strPath = "";

         //      }
         //      else
         //      {

         //         auto psystem = system();

         //         auto pnode = psystem->node();

         //         imagekey.set_path(pnode->expand_env(szPath));

         //         imagekey.m_iIcon = iIndex;

         //         imagekey.m_strExtension = "";

         //      }

         //   }

         //}
         //else
         //{

          hrExtractImage = getfileimage.m_pshellfolder->GetUIObjectOf(
               hwnd,
               1,
             getfileimage.m_itemidlistChild,
               IID_IExtractImage,
               nullptr,
               (void **)&piextractimage);


            if (piextractimage)
            {

               SIZE s;

               s.cx = 48;

               s.cy = 48;

               DWORD dwDepth = 32;

               DWORD dwFlags = 0;

               if (SUCCEEDED(hrGetLocation = piextractimage->GetLocation(

                  wszPath,
                  sizeof(wszPath),
                  nullptr,
                  &s,
                  dwDepth,
                  &dwFlags)))
               {


                  if (wcscmp(wszPath, L"*") == 0)
                  {

                     getfileimage.m_imagekey.m_iIcon = I32_MINIMUM;

                     getfileimage.m_imagekey.set_path(strFileParam);

                     getfileimage.m_imagekey.m_strPath = "";

                  }
                  else
                  {

                     auto psystem = system();

                     auto pnode = psystem->node();

                     getfileimage.m_imagekey.set_path(pnode->expand_environment_variables(wszPath));

                     getfileimage.m_imagekey.m_iIcon = 0;

                     getfileimage.m_imagekey.m_strExtension = "";

                  }

               }

            }
            else
            {

               getfileimage.m_imagekey.set_path(strFileParam);

               getfileimage.m_imagekey.m_iIcon = 0;

            }

         //}

      }

      if (FAILED(hrExtractImage) && getfileimage.m_pshellfolder && getfileimage.m_itemidlistChild.m_pidl)
      {

         hrExtractIconUI = getfileimage.m_pshellfolder->GetUIObjectOf(
            hwnd,
            1,
            getfileimage.m_itemidlistChild,
            IID_IExtractIconW,
            nullptr,
            (void **)&piextracticon);

      }

      ::u32 uExtractIconLocationFlags = 0;

      string strIconLocation;

      if(piextracticon)
      {

         ::i32 iIcon = 0;

         if (SUCCEEDED(hrIconLocation = piextracticon->GetIconLocation(
            iType,
            wszPath,
            sizeof(wszPath) / sizeof(wszPath[0]),
            &iIcon,
            &uExtractIconLocationFlags)))
         {

            if (wcscmp(wszPath, L"*") == 0)
            {

               getfileimage.m_imagekey.m_iIcon = I32_MINIMUM;

               getfileimage.m_imagekey.set_extension(strFileParam);

               getfileimage.m_imagekey.m_strPath = "";

            }
            else
            {

               strIconLocation = pnode->expand_environment_variables(wszPath);

               getfileimage.m_imagekey.set_path(strIconLocation);

               getfileimage.m_imagekey.m_iIcon = iIcon;

               getfileimage.m_imagekey.m_strExtension = "";

            }

         }

      }

      ::file::path pathTarget;

      if (((FAILED(hrIconLocation) && FAILED(hrGetLocation))
         || getfileimage.m_imagekey.m_iIcon == I32_MINIMUM
         || !m_papplication->file()->exists(strIconLocation))
         && strFileParam.case_insensitive_ends(".lnk"))
      {

         auto plink = path_system()->resolve_link(strFileParam);

         if (plink)
         {

            auto pathTarget = plink->m_pathTarget;

            if (!m_papplication->file()->exists(pathTarget)
            && !m_papplication->directory()->is(pathTarget))
            {

               if (pathTarget.case_insensitive_ends(".exe"))
               {

                  getfileimage.m_imagekey.set_path(pathTarget);

               }
               else
               {

                  getfileimage.m_imagekey.set_path("");

               }

               get_image_by_file_extension(getfileimage);

               return true;

            }

         }

         pathTarget = plink->m_pathTarget;

         if (plink->m_elink & ::file::e_link_icon && file()->exists(plink->m_pathIcon))
         {

            if (plink->m_pathIcon.case_insensitive_ends(".ico"))
            {

               set_image_ico(plink->m_pathIcon, getfileimage);

            }
            else
            {

               getfileimage.m_imagekey.m_iIcon = plink->m_iIcon;

               set_image_resource(plink->m_pathIcon, getfileimage);

            }

            return true;

         }

         //if (FAILED(hrIconLocation) && FAILED(hrGetLocation))
         //{

            getfileimage.m_imagekey.set_path(pathTarget);

            //getfileimage.m_iImage = get_file_image(getfileimage.m_imagekey, getfileimage.m_wstrExtra, getfileimage.m_imagekey.m_cr);

            _get_file_image(getfileimage);

            //return getfileimage.m_iImage;
            return true;

         //}

      }
      else
      {

         pathTarget = strFileParam;

      }

      if (getfileimage.m_imagekey.m_iIcon == I32_MINIMUM)
      {

         if (getfileimage.m_imagekey.m_strShellThemePrefix.has_character())
         {

            string strExtension = pathTarget.final_extension();

            image_key imagekeyTheme;

            string strFooPath = getfileimage.m_imagekey.m_strShellThemePrefix + "foo." + strExtension;

            imagekeyTheme.set_path(strFooPath);

            imagekeyTheme.m_iIcon = 0;

            if (contains_image(imagekeyTheme, getfileimage.m_iImage))
            {

               //return getfileimage.m_iImage;

               return true;

            }

            string strIcon;

            strIcon = directory_system()->roaming() / "shell/app_theme" / getfileimage.m_imagekey.m_strShellThemePrefix + strExtension + ".ico";

            if (m_papplication->file()->exists(strIcon))
            {

               if (reserve_image(getfileimage))
               {

                  set_icon(strIcon, getfileimage);

               }

               //return getfileimage.m_iImage;
               return true;

            }

         }

         if (wcscmp(wszPath, L"*") == 0)
         {

            get_image_by_file_extension(getfileimage);

            return true;

         }

      }

      if (uExtractIconLocationFlags & GIL_NOTFILENAME)
      {

         if (reserve_image(getfileimage))
         {

            HICON hicon = nullptr;

            HRESULT hrExtract = E_FAIL;

            _synchronous_lock synchronouslock(synchronization());

            auto iaSize = m_iaSize;

            synchronouslock.unlock();

            for (auto iSize : iaSize)
            {

               if (iSize <= 16)
               {

                  if (SUCCEEDED(hrExtract = piextracticon->Extract(

                     wszPath,
                     getfileimage.m_imagekey.m_iIcon,
                     nullptr,
                     &hicon,
                     iSize << 16)))
                  {

                     add_icon(iSize, hicon, getfileimage);

                     ::DestroyIcon(hicon);

                  }

               }
               else
               {

                  if (SUCCEEDED(hrExtract = piextracticon->Extract(

                     wszPath,
                     getfileimage.m_imagekey.m_iIcon,
                     &hicon,
                     nullptr,
                     iSize)))
                  {

                     add_icon(iSize, hicon, getfileimage);

                     ::DestroyIcon(hicon);

                  }

               }

            }

         }

         //return getfileimage.m_iImage;

         return true;

      }
      else if (strIconLocation.has_character())
      {

         if (strIconLocation.case_insensitive_ends(".ico"))
         {

            set_image_ico(strIconLocation, getfileimage);

         }
         else
         {

            set_image_resource(strIconLocation, getfileimage);

         }

         //return getfileimage.m_iImage;

         return true;

      }


      //if (imagekey.m_iIcon >= 0 && strFileParam.length() > 0)
      //{

      //   SHFILEINFOW shfi16;

      //   SHFILEINFOW shfi48;

      //   wstring wstrPath(strFileParam);

      //   SHGetFileInfoW(
      //   wstrPath,
      //   FILE_ATTRIBUTE_NORMAL,
      //   &shfi16,
      //   sizeof(shfi16),
      //   SHGFI_ICON
      //   | SHGFI_SMALLICON);

      //   SHGetFileInfoW(
      //   wstrPath,
      //   FILE_ATTRIBUTE_NORMAL,
      //   &shfi48,
      //   sizeof(shfi48),
      //   SHGFI_ICON
      //   | SHGFI_LARGEICON);

      //   bool b16 = false;

      //   bool b48 = false;

      //   if (shfi16.hIcon != nullptr || shfi48.hIcon != nullptr)
      //   {

      //      if (reserve_image(imagekey, getfileimage.m_iImage))
      //      {

      //         add_icon_set(&shfi16, &shfi48, colorBackground, b16, b48, getfileimage.m_iImage);

      //         if (!b16 && shfi16.hIcon != nullptr)
      //         {

      //            ::DestroyIcon(shfi16.hIcon);

      //         }

      //         if (!b48 && shfi48.hIcon != nullptr)
      //         {

      //            ::DestroyIcon(shfi48.hIcon);

      //         }


      //      }

      //   }

      //}

      getfileimage.m_imagekey.set_extension(pathTarget);

      getfileimage.m_imagekey.m_strPath.empty();

      getfileimage.m_imagekey.m_iIcon = 0;

      get_image_by_file_extension(getfileimage);

      return true;

   }


   bool shell::get_image_by_file_extension(::user::shell::_get_file_image_ & getfileimage)
   {
      get_image_by_file_extension(static_cast<_get_file_image_ &>(getfileimage));
      return getfileimage.m_iImage >= 0;
   }

   void shell::get_image_by_file_extension(_get_file_image_ & getfileimage)
   {

      if (reserve_image(getfileimage))
      {

         SHFILEINFOW shfi = {};

         wstring wstrFilePath;

         if (getfileimage.m_imagekey.m_eattribute.is(e_file_attribute_directory))
         {

            SHGetFileInfoW(
               L"foo",
               FILE_ATTRIBUTE_DIRECTORY,
               &shfi,
               sizeof(shfi),
               SHGFI_USEFILEATTRIBUTES
               | SHGFI_SYSICONINDEX);


         }
         else
         {

            wstrFilePath = wstring(L"foo.") + wstring(getfileimage.m_imagekey.m_strExtension);

            SHGetFileInfoW(
               wstrFilePath,
               FILE_ATTRIBUTE_NORMAL,
               &shfi,
               sizeof(shfi),
               SHGFI_USEFILEATTRIBUTES |
               SHGFI_SYSICONINDEX);

         }

         add_system_icon(shfi.iIcon, getfileimage);

      }

//      return iImage;

   }


   //index shell::GetCSIDL(LPITEMIDLIST piidl)

   //{
   //   LPITEMIDLIST ppidl;

   //   ::i32 csidla[] =
   //   {
   //      CSIDL_DESKTOP,
   //      CSIDL_DRIVES,
   //      CSIDL_PERSONAL,
   //      CSIDL_NETHOOD,
   //      CSIDL_NETWORK,
   //      CSIDL_BITBUCKET,
   //      -1,
   //   };

   //   ::i32 * pcsidl = csidla;

   //   while (*pcsidl != -1)
   //   {
   //      if (SUCCEEDED(SHGetSpecialFolderLocation(
   //                    nullptr,
   //                    *pcsidl,
   //                    &ppidl)))
   //      {
   //         if (_017ItemIDListIsEqual(ppidl, piidl))

   //         {
   //            m_pmalloc->Free(ppidl);
   //            break;
   //         }
   //         m_pmalloc->Free(ppidl);
   //      }
   //      pcsidl++;
   //   }

   //   return *pcsidl;


   //}


   //index shell::GetCSIDLSort(::collection::index iCsidl)
   //{
   //   switch (iCsidl)
   //   {
   //   case CSIDL_DESKTOP:
   //      return 100;
   //   case CSIDL_PERSONAL:
   //      return 200;
   //   case CSIDL_DRIVES:
   //      return 300;
   //   case CSIDL_NETHOOD:
   //      return 1000;
   //   default:
   //      return 2000 + iCsidl;
   //   }

   //}


   shell::enum_folder shell::get_folder_type(::particle * pparticle, const ::scoped_string & scopedstr)
   {

   //    return get_folder_type(pparticle, utf8_to_unicode(scopedstr));
   //
   // }
   //
   //
   // shell::enum_folder shell::get_folder_type(::particle * pparticle, const ::wstring & wstrPath)
   // {

      string strPath(scopedstr);

      //unicode_to_utf8(strPath, wstrPath);

      auto psystem = system();

      auto pacmedir = psystem->m_pdirectorysystem;

      if (pacmedir->is(strPath))
      {

         return e_folder_file_system;

      }
      else
      {

         //zip_context zipcontext(this);

         //if (zipcontext.is_unzippable(strPath))
         //{

         //   return e_folder_zip;

         //}
         //else
         {

            return e_folder_none;

         }

      }

   }


   //::i32 shell::_get_file_image(const image_key & key)
   bool shell::_get_file_image(::user::shell::_get_file_image_ & getfileimage)
   {

      return _get_file_image((_get_file_image_ &)getfileimage);

   }


   bool shell::_get_file_image(_get_file_image_ & getfileimage)
   {

      getfileimage.m_iImage = I32_MINIMUM;

      if (getfileimage.m_imagekey.m_strPath.case_insensitive_begins("uifs:"))
      {

         if (reserve_image(getfileimage))
         {

            ::file::path path = m_papplication->directory()->matter("cloud.ico");

            set_icon(path, getfileimage);

         }

         //return iImage;
         return true;

      }
      else if (getfileimage.m_imagekey.m_strPath.case_insensitive_begins("fs:"))
      {

         if (reserve_image(getfileimage))
         {

            ::file::path path = m_papplication->directory()->matter("remote.ico");

            set_icon(path, getfileimage);

         }

         //return iImage;

         return true;

      }
      else if (getfileimage.m_imagekey.m_strPath.case_insensitive_begins("ftp:"))
      {

         if (reserve_image(getfileimage))
         {

            ::file::path path = m_papplication->directory()->matter("ftp.ico");

            set_icon(path, getfileimage);

         }

         //return iImage;

         return true;

      }

      if (getfileimage.m_imagekey.m_strPath.case_insensitive_ends(".aura"))
      {

         string str = m_papplication->file()->as_string(getfileimage.m_imagekey.m_strPath);

         if (str.case_insensitive_begins_eat("ca2prompt\r\n"))
         {

            str.trim();


         }

         //return iImage;

         return true;

      }

#if !defined(__REACTOS__)
      if (getfileimage.m_knownfoldermanager)
      {

         auto pknownfolderstruct = get_known_folder_struct(getfileimage.m_imagekey.m_strPath);

         if (pknownfolderstruct)
         {

            comptr < IKnownFolder > pknownfolder;

            HRESULT hrGetFolder = getfileimage.m_knownfoldermanager->GetFolder(pknownfolderstruct->m_knownfolderid, &pknownfolder);

            if (SUCCEEDED(hrGetFolder) && pknownfolder)
            {

               KNOWNFOLDER_DEFINITION definition = {};

               HRESULT hrFolderDefinition = pknownfolder->GetFolderDefinition(&definition);

               if (SUCCEEDED(hrFolderDefinition))
               {

                  ::i32 & iImage = m_imagemap[getfileimage.m_imagekey];

                  if (iImage >= 0)
                  {

                     getfileimage.m_iImage = iImage;

                  }
                  else
                  {

                     string strResource = definition.pszIcon;

                     string_array_base stra;

                     stra.explode(",", strResource);

                     if (stra.get_size() == 2)
                     {

                        getfileimage.m_imagekey.m_strPath = stra[0];

                        getfileimage.m_imagekey.m_iIcon = atoi(stra[1]);

                        set_image_resource(stra[0], getfileimage);

                        iImage = getfileimage.m_iImage;

                        return true;

                     }

                  }

               }

            }

         }

      }

#endif

      SHFILEINFOW shfi = {};

      if (getfileimage.m_imagekey.m_strPath.length() == 2
         && ansi_char_isalpha(getfileimage.m_imagekey.m_strPath[0])
         && getfileimage.m_imagekey.m_strPath[1] == ':')
      {

         ::wstring wstrPath(getfileimage.m_imagekey.m_strPath);

         wstrPath += L"\\";

         if (SHGetFileInfoW(wstrPath, 0, &shfi, sizeof(shfi), SHGFI_ICONLOCATION))
         {

            string strIconLocation = shfi.szDisplayName;

            if (strIconLocation.has_character())
            {

               //getfileimage.m_imagekey.m_strPath = strPath;

               //if (!strPath.case_insensitive_ends(".ico"))
               //{

               //}

               //if (reserve_image(getfileimage))
               //{

                  if (strIconLocation.case_insensitive_ends(".ico"))
                  {

                     set_image_ico(strIconLocation, getfileimage);

                  }
                  else
                  {

                     getfileimage.m_imagekey.m_iIcon = shfi.iIcon;

                     set_image_resource(strIconLocation, getfileimage);

                  }

                  //return getfileimage.m_iImage;
                  return true;

               //}

            }

         }

      }



      //// Check for URL addresses like uifs://, http://, or ftp://
      //// Except A: B: C: (Windows drive letters)
      //// And then should find icon by extension if
      //// it is a file or as folder otherwise.

      //character_count iFind = imagekey.m_strPath.case_insensitive_find("://");

      //character_count iFind2 = imagekey.m_strPath.case_insensitive_find(":");

      //if (iFind >= 0 || iFind2 >= 2)
      //{

      //   string strProtocol = imagekey.m_strPath.left(maximum(iFind, iFind2));

      //   ::i32 i = 0;

      //   while (i < strProtocol.length() && character_isalnum(strProtocol[i]))
      //   {

      //      i++;

      //   }

      //   if (i > 0 && i == strProtocol.length())
      //   {

      //      // heuristically valid protocol
      //      return get_image_by_file_extension(imagekey);

      //   }

      //   if (imagekey.m_eattribute.has(file_attribute_directory))
      //   {

      //      return get_image_by_file_extension(imagekey);

      //   }

      //}

      string strExtension;

      if (getfileimage.m_imagekey.m_strPath.case_insensitive_ends(".sln"))
      {

         //output_debug_string("test .sln");

      }

      string str(getfileimage.m_imagekey.m_strPath);

      if (str == "foo")
      {

         get_image_by_file_extension(getfileimage);

         return true;

      }

      if (str.begins_eat("foo."))
      {

         get_image_by_file_extension(getfileimage);

         return true;

      }

      processed_path(getfileimage);

      ::file::path pathProcessed = getfileimage.m_pathProcessed;

      ::file::path pathFolder = pathProcessed.folder();

      //itemidlist idlist;

      bool bParseError = false;

      try
      {

         getfileimage.m_itemidlist.parse(pathProcessed);

      }
      catch (...)
      {

         bParseError = true;

      }

      if (bParseError)
      {

         get_image_by_file_extension(getfileimage);

         return true;

      }

    /*  itemidlist idlistAbsolute = idlist;

      itemidlist idlistChild;

      idlistChild = idlistAbsolute.last();

      if (idlistChild.m_pidl)
      {

         idlistAbsolute = idlist - 1;

      }
      else
      {

         idlistAbsolute = nullptr;

         idlistChild = idlist;

      }*/

      return _internal_get_file_image(getfileimage);

      //return getfileimage.m_iImage;

      //return true;

   }


   //::i32 _017ItemIDListGetLen(LPITEMIDLIST piidl)

   //{
   //   if (piidl == nullptr)

   //      return 0;
   //   LPSHITEMID  pshiid = (LPSHITEMID)lpiidl;

   //   LPSHITEMID  pshiidLast = nullptr;

   //   USHORT cb;
   //   ::i32 iLen = 0;
   //   while (true)
   //   {
   //      cb = pshiid->cb;

   //      iLen += cb;
   //      if (cb == 0)
   //         break;
   //      pshiidLast = lpshiid;

   //      pshiid = (LPSHITEMID)(((::u8 *)lpshiid) + cb);


   //   }

   //   return iLen;

   //}


   void shell::initialize(::particle * pparticle)
   {

      if (m_bInitialized)
      {

         return;

      }

      //auto estatus = 
      
      ::user::shell::initialize(pparticle);

      //if (!estatus)
      //{

      //   return estatus;

      //}

      //estatus = construct_newø(m_pmessagequeue);


      //if (!estatus)
      //{

      //   return estatus;

      //}

      //m_pmessagequeue->create_message_queue("user::shell", this);

      //return estatus;

   }


   void shell::init_task()
   {

      node()->defer_co_initialize_ex(false);

      ::user::shell::init_task();

   }


   void shell::run()
   {

      node()->defer_co_initialize_ex(false);




      //m_thumbnailhandlerfactory.CoCreateInstance(CLSID_ThumbnailHandlerFactory);

      //auto estatus = 
      
      ::user::shell::run();

      //if (!estatus)
      //{

      //   return estatus;

      //}

      //return estatus;

   }


   void shell::add_system_icon(::i32 iIcon, _get_file_image_ & getfileimage)
   {

      _synchronous_lock synchronouslock(synchronization());

      auto iaSize = m_iaSize;

      synchronouslock.unlock();

      for (auto iSize : iaSize)
      {

         //getfileimage.m_iImage = add_system_icon(iSize, iIcon, getfileimage);
         add_system_icon(iSize, iIcon, getfileimage);

      }

      //return iImage;

   }


   void shell::set_icon(const ::file::path & pathIconParam, ::user::shell::_get_file_image_ & getfileimageParam)
   {

      auto & getfileimage = (_get_file_image_ &)getfileimageParam;

      if (pathIconParam.case_insensitive_ends(".ico"))
      {

         _synchronous_lock synchronouslock(synchronization());

         auto iaSize = m_iaSize;

         synchronouslock.unlock();

         ::file::path path = m_papplication->defer_process_matter_path(pathIconParam);

         for (auto iSize : m_iaSize)
         {

            HICON hicon = (HICON)LoadImageW(nullptr, wstring(path), IMAGE_ICON, iSize, iSize, LR_LOADFROMFILE);

            if (hicon == nullptr)
            {

               auto lasterror = ::windows::get_last_error();

               output_debug_string("LastError = " + ::as_string(lasterror.m_uLastError));

            }

            add_icon(iSize, hicon, getfileimage);

            ::DestroyIcon(hicon);

         }

      }
      else
      {

         ::user::shell::set_icon(getfileimage.m_iImage, pathIconParam, draw2d_domain());

      }

      //return get;

   }


   void shell::add_icon(::i32 iSize, HICON hicon, _get_file_image_ & getfileimage)
   {

      auto pwindowingicon = create_newø < ::windowing_win32::icon >();

      pwindowingicon->add_icon(hicon);

      auto pimageicon = createø < ::image::icon >();
     
      pimageicon->initialize_with_windowing_icon(pwindowingicon);

      ::image::image_source imagesource(pimageicon);

      set_image(getfileimage.m_iImage, iSize, imagesource, draw2d_domain());

   }


   void shell::add_system_icon(::i32 iSize, ::i32 iIcon, _get_file_image_ & getfileimage)
   {

      bool bUsed = false;

      if (iSize <= 16)
      {

         add_system_icon(iSize, getfileimage.m_pimagelistSmall, iIcon, getfileimage);

      }
      else if (iSize <= 32)
      {

         add_system_icon(iSize, getfileimage.m_pimagelistLarge, iIcon, getfileimage);

      }
      else if (iSize <= 48)
      {

         add_system_icon(iSize, getfileimage.m_pimagelistExtraLarge, iIcon, getfileimage);

      }
      else
      {

         add_system_icon(iSize, getfileimage.m_pimagelistJumbo, iIcon, getfileimage);

      }

   }


   void shell::add_system_icon(::i32 iSize, IImageList * pil, ::i32 iIcon, _get_file_image_ & getfileimage)
   {

      if (pil != nullptr)
      {

         auto timeStart = ::std::chrono::steady_clock::now();

         HICON hicon = nullptr;

         if (iIcon == 356)
         {

            warning() << "iIcon == 356";

         }

         HRESULT hr = pil->GetIcon(iIcon, ILD_TRANSPARENT, &hicon);

         auto timeAfterGetIcon = ::std::chrono::steady_clock::now();

         if (hicon != nullptr)
         {

            add_icon(iSize, hicon, getfileimage);

            ::DestroyIcon(hicon);

         }

         auto timeAfterSetImage = ::std::chrono::steady_clock::now();
         auto iGetIconMilliseconds = ::std::chrono::duration_cast<::std::chrono::milliseconds>(
            timeAfterGetIcon - timeStart).count();
         auto iSetImageMilliseconds = ::std::chrono::duration_cast<::std::chrono::milliseconds>(
            timeAfterSetImage - timeAfterGetIcon).count();

         if (iGetIconMilliseconds + iSetImageMilliseconds >= 10)
         {

            informationf(
               "[shell.icon.performance] size=%d index=%d get_icon=%lldms set_image=%lldms hr=0x%08x",
               iSize,
               iIcon,
               iGetIconMilliseconds,
               iSetImageMilliseconds,
               (unsigned int)hr);

         }

      }

      //return iImage;

   }


   void shell::set_image_ico(const ::scoped_string & scopedstrIconLocation, _get_file_image_ & getfileimage)
   {

      ASSERT(scopedstrIconLocation.case_insensitive_ends(".ico"));

      getfileimage.m_imagekey.set_path(scopedstrIconLocation, false);

      getfileimage.m_imagekey.m_iIcon = 0;

      if (reserve_image(getfileimage))
      {

         set_icon(scopedstrIconLocation, getfileimage);

      }

   }


   void shell::set_image_resource(const ::scoped_string & scopedstrIconLocation, _get_file_image_ & getfileimage)
   {

      ASSERT(!scopedstrIconLocation.case_insensitive_ends(".ico"));

      //image_key imagekeyIco;

      getfileimage.m_imagekey.set_path(scopedstrIconLocation, false);

      //getfileimage.m_imagekey.m_iIcon = imagekey.m_iIcon;

      if (reserve_image(getfileimage))
      {

         ::cast < aura_windows::node > pnode = node();

         _synchronous_lock synchronouslock(synchronization());

         auto iaSize = m_iaSize;

         synchronouslock.unlock();

         for (auto iSize : iaSize)
         {

            ::i32 iSizeOut = iSize;

            HICON hicon = pnode->extract_resource_icon(scopedstrIconLocation, iSizeOut, iSizeOut, getfileimage.m_imagekey.m_iIcon);

            if (hicon == nullptr && getfileimage.m_imagekey.m_iIcon == 0)
            {

               hicon = pnode->extract_resource_icon(scopedstrIconLocation, iSizeOut, iSizeOut, I32_MINIMUM);

            }

            add_icon(iSize, hicon, getfileimage);

            ::DestroyIcon(hicon);

         }

      }

   }


   void shell::destroy()
   {

      return ::user::shell::destroy();

   }


} // namespace windows


namespace core
{


   


} // namespace core



