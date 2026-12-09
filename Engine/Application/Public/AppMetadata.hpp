#include "ExportImport.h"
#if !defined( B33_APP_METADATA_H )
#    define B33_APP_METADATA_H

#    include <B33Core.h>

namespace B33::App
{

struct Metadata
{
    using String = ::std::string;

    struct
    {
        i32 Major;
        i32 Minor;
        i32 Patch;
    } AppVersion;

    struct
    {
        i32 Major;
        i32 Minor;
        i32 Patch;
    } EngineVersion;

    String AppName;
};

class AppMetadata
{
    using StringView = ::std::string_view;

    __B33_API AppMetadata();

  public:
    ~AppMetadata() noexcept = default;

    AppMetadata( AppMetadata && )            = delete;
    AppMetadata &operator=( AppMetadata && ) = delete;

    AppMetadata( const AppMetadata & )            = delete;
    AppMetadata &operator=( const AppMetadata & ) = delete;

    // Getters // -----------------------------------------------------------------------------------------------------
  public:
    __B33_API static AppMetadata &Get();

    __B33_API const Metadata &GetMetadata() const;

    // Methods // -----------------------------------------------------------------------------------------------------
  public:
    __B33_API bool LoadMetadata( StringView metadataPath );

  private:
    Metadata m_Metadata;

  private:
};

} // namespace B33::App
#endif // !B33_APP_METADATA_H
