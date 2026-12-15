//
// Created by camilo on 2026-12-14 12:39 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//
#include "platform.h"
#include "audio.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "acme/prototype/prototype/memory.h"

#include <mutex>
#include <roapi.h>
#include <shcore.h>
#include <shlwapi.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Core.h>
#include <winrt/Windows.Media.Playback.h>
#include <winrt/Windows.Storage.Streams.h>

#pragma comment(lib, "Shcore.lib")
#pragma comment(lib, "Shlwapi.lib")
#pragma comment(lib, "WindowsApp.lib")


namespace windows
{



   namespace nano
   {


      namespace audio
      {


         struct audio::playback_state
         {
            std::mutex mutex;
            winrt::Windows::Media::Playback::MediaPlayer player{ nullptr };
         };


         audio::audio() :
            m_playback(std::make_unique<playback_state>())
         {
         }


         audio::~audio()
         {

         }

         
         void audio::play_audio(const ::payload& payload)
         {

            auto bytes = this->file()->as_memory(payload);
            if (bytes.size() == 0 || bytes.size() > UINT_MAX)
            {
               winrt::throw_hresult(E_INVALIDARG);
            }

            // A UI thread may already have a single-threaded apartment.
            const auto initialized = ::RoInitialize(RO_INIT_MULTITHREADED);
            if (initialized != RPC_E_CHANGED_MODE)
            {
               winrt::check_hresult(initialized);
            }
            struct apartment_scope
            {
               HRESULT result;
               ~apartment_scope()
               {
                  if (SUCCEEDED(result))
                  {
                     ::RoUninitialize();
                  }
               }
            } apartment{ initialized };

            winrt::com_ptr<IStream> memoryStream;
            memoryStream.attach(::SHCreateMemStream(bytes.data(), static_cast<UINT>(bytes.size())));
            if (!memoryStream)
            {
               winrt::throw_hresult(E_OUTOFMEMORY);
            }

            using winrt::Windows::Storage::Streams::IRandomAccessStream;
            IRandomAccessStream stream{ nullptr };
            winrt::check_hresult(::CreateRandomAccessStreamOverStream(
               memoryStream.get(), BSOS_DEFAULT, winrt::guid_of<IRandomAccessStream>(),
               winrt::put_abi(stream)));

            const auto source = winrt::Windows::Media::Core::MediaSource::CreateFromStream(stream, L"");
            const std::lock_guard lock(m_playback->mutex);
            if (!m_playback->player)
            {
               using winrt::Windows::Media::Playback::MediaPlayer;
               m_playback->player = MediaPlayer{};
               m_playback->player.MediaFailed([](const auto&, const auto& args)
               {
                  ::OutputDebugStringW(args.ErrorMessage().c_str());
               });
            }
            m_playback->player.Source(source);
            m_playback->player.Play();
         }


      } // namespace audio


   }// namespace nano


} // namespace windows



