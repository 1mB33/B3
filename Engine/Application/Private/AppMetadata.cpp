#include "B33App.h"
#include "B33Core.h"

#include "AppMetadata.hpp"

namespace B33::App
{

using namespace ::std;
using namespace ::B33::Core;
using namespace ::B33::Core::Debug;

// ---------------------------------------------------------------------------------------------------------------------
AppMetadata::AppMetadata() {}

// ---------------------------------------------------------------------------------------------------------------------
AppMetadata &AppMetadata::Get()
{
    static AppMetadata instance;
    return instance;
}

// ----------------------------------------------------------------------------
const Metadata &AppMetadata::GetMetadata() const
{
    return m_Metadata;
}

// ----------------------------------------------------------------------------
bool AppMetadata::LoadMetadata( StringView metadataPath )
{
    using FileStream = ::std::fstream;
    using String     = ::std::string;

    Metadata metadata {};
    String   buffer;

    FileStream metadataFile( metadataPath.cbegin(), ios_base::in );
    if ( !metadataFile.is_open() || metadataFile.bad() )
    {
        return false;
    }

    while ( !( metadataFile >> buffer ).eof() )
    {
        if ( buffer == "appVersion:" )
        {
            metadataFile >> buffer;
            metadata.AppVersion.Major = static_cast<i32>( atoi( buffer.c_str() ) );
            metadataFile >> buffer;
            metadata.AppVersion.Minor = static_cast<i32>( atoi( buffer.c_str() ) );
            metadataFile >> buffer;
            metadata.AppVersion.Patch = static_cast<i32>( atoi( buffer.c_str() ) );
            B33_INFO( L"Loaded app version: %d %d %d",
                      metadata.AppVersion.Major,
                      metadata.AppVersion.Minor,
                      metadata.AppVersion.Patch );
        }
        if ( buffer == "engineVersion:" )
        {
            metadataFile >> buffer;
            metadata.EngineVersion.Major = static_cast<i32>( atoi( buffer.c_str() ) );
            metadataFile >> buffer;
            metadata.EngineVersion.Minor = static_cast<i32>( atoi( buffer.c_str() ) );
            metadataFile >> buffer;
            metadata.EngineVersion.Patch = static_cast<i32>( atoi( buffer.c_str() ) );
            B33_INFO( L"Loaded engine version: %d %d %d",
                      metadata.EngineVersion.Major,
                      metadata.EngineVersion.Minor,
                      metadata.EngineVersion.Patch );
        }
        if ( buffer == "appName:" )
        {
            // Get rid of the tag
            metadataFile >> buffer;
            while ( true )
            {
                metadata.AppName = ( metadata.AppName.empty() ? "" : metadata.AppName + " " ) + buffer;
                if ( ( metadataFile >> buffer ).peek() != '\n' )
                {
                    break;
                }
            }

            B33_INFO( L"Loaded app name: %s", metadata.AppName.c_str() );
        }
    }

    m_Metadata = std::move( metadata );
    return true;
}

} // namespace B33::App
