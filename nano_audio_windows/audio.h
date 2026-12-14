//
// Created by camilo on 2026-12-14 12:38 <3ThomasBorregaardSørensen!! Mummi!! bilbo!!
//
#pragma once


#include "acme/nano/audio/audio.h"
#include <memory>


namespace windows
{


   namespace nano
   {


      namespace audio
      {


         class CLASS_DECL_NANO_AUDIO_WINDOWS audio :
            virtual public ::nano::audio::audio
         {
         public:


            audio();
            ~audio() override;



            void play_audio(const ::payload& payload) override;

         private:
            struct playback_state;
            std::unique_ptr<playback_state> m_playback;

         };


      } // namespace audio


   }// namespace nano


} // namespace windows



