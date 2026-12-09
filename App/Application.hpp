///
/// @file Application.hpp
/// @author geffevil
/// @copyright (c) geffevil 2025 - 2026
/// @brief Core class of the engine
///
/// This Source Code Form is subject to the terms of the Mozilla Public
/// License, v. 2.0. If a copy of the MPL was not distributed with this
/// file, You can obtain one at http://mozilla.org/MPL/2.0/.
///

#pragma once
#include "Core/Presentation/Window.hpp"
#include <cassert>
#include <vector>
#include <vulkan/vulkan.hpp>

#include <Common/Common.hpp>
#include <Core/Rendering/Device.hpp>
#include <Core/Debug/VulkanValidation.hpp>

namespace pgr::App {

    /* TODO: Create a proper configuration system */
    struct AppManifest {

        enum PropertyBits : u32 {            
            eUseValidations = 1 << 1,
        };

        struct {
            u16 Major;
            u16 Minor; 
            u16 Patch; 
            u16 Build; 
        } Version;
        
        char Name[32];
                   
        PropertyBits Properties;
  
        PGRAPI PGR_NODISCARD AppManifest& SetVersion(uint16_t major, uint16_t minor) noexcept 
            { Version = {major, minor, 0, 0}; return *this; }
        PGRAPI PGR_NODISCARD AppManifest& SetVersion(uint16_t major, uint16_t minor, uint16_t patch, uint16_t build) noexcept 
            { Version = {major, minor, patch, build}; return *this; }

        PGRAPI PGR_NODISCARD AppManifest& SetProperties(PropertyBits props) 
            { Properties = props; return *this; } 
        
        PGRAPI PGR_NODISCARD AppManifest& SetName(const char* name) 
            { std::strncpy(Name, name, 31); Name[31] = '\0'; return  *this; }
                    
        PGRAPI PGR_NODISCARD AppManifest& FromFile(const char* fileName) { return *this; }

    };

    class alignas(64) Application {

        public:
            enum Status { eAppReload = -1, eOk, eError };

        public:
            PGRAPI Application(const AppManifest& manifest);
            PGRAPI ~Application();
            PGRAPI PGR_NODISCARD Status Start();

            /* Static wrappers */
            PGR_NODISCARD inline static const double&                  GlobalClock()  { 
                assert(self && "Calling application functions before application was initialized!"); 
                return self->mGlobalClock; 
            }

            //PGR_NODISCARD inline static const AppManifest*             Manifest()     { assert(self); return self->mManifest;    }
            
            PGR_NODISCARD inline static const Core::Rendering::Device& UsedDevice()   { 
                assert(self && "Calling application functions before application was initialized!"); 
                return self->mUsedDevice;  
            }
            
            //PGR_NODISCARD inline static       Core::Caching::Cache&    Cache()        { assert(self); return self->mCache;       }

        protected:
            virtual int SelectDevice(const std::vector<Core::Rendering::GPU>& devices) noexcept;

            /* Initial settings */
            virtual Core::Presentation::VideoMode InitialVideoMode() noexcept;
          
        private:
            inline static Application* self = nullptr;

            /* All things here live forever */
            double                   mGlobalClock;
            Core::Rendering::Device  mUsedDevice;
            //Core::Caching::Cache     mCache;

            /* These are not exposed */
            vk::Instance             mVkInstance;
            Debug::VulkanValidation  mValidations;
        };
}
