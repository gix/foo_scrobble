#include "ScrobbleConfig.h"
#include "ScrobbleService.h"
#include "WebService.h"

namespace foo_scrobble
{
namespace
{

class ScrobbleCommands : public mainmenu_commands
{
public:
    virtual ~ScrobbleCommands() = default;

    enum
    {
        ToggleScrobblingCommand = 0,
        LoveTrackCommand = 1,
        CommandCount
    };

    t_uint32 get_command_count() override { return CommandCount; }

    GUID get_command(t_uint32 p_index) override
    {
        switch (p_index) {
        case ToggleScrobblingCommand:
            // {7C90ACEF-2858-49AD-B614-F3FD4C848149}
            return {0x7C90ACEF,
                    0x2858,
                    0x49AD,
                    {0xB6, 0x14, 0xF3, 0xFD, 0x4C, 0x84, 0x81, 0x49}};
        case LoveTrackCommand:
            // {6C42B687-0C6C-43FB-BBDD-EE8ABD94B81F}
            return {0x6C42B687,
                    0x0C6C,
                    0x43FB,
                    {0xBB, 0xDD, 0xEE, 0x8A, 0xBD, 0x94, 0xB8, 0x1F}};
        default:
            uBugCheck();
        }
    }

    void get_name(t_uint32 p_index, pfc::string_base& p_out) override
    {
        switch (p_index) {
        case ToggleScrobblingCommand:
            p_out = "Scrobble tracks";
            break;
        case LoveTrackCommand:
            p_out = "Love Track";
            break;
        default:
            uBugCheck();
        }
    }

    bool get_description(t_uint32 p_index, pfc::string_base& p_out) override
    {
        switch (p_index) {
        case ToggleScrobblingCommand:
            p_out = "Enables or disables scrobbling tracks to last.fm";
            return true;
        case LoveTrackCommand:
            p_out = "Love the currently playing track on Last.fm";
            return true;
        default:
            uBugCheck();
        }
    }

    GUID get_parent() override { return mainmenu_groups::playback; }

    bool get_display(t_uint32 p_index, pfc::string_base& p_text,
                     t_uint32& p_flags) override
    {
        switch (p_index) {
        case ToggleScrobblingCommand:
            get_name(p_index, p_text);
            p_flags = Config.EnableScrobbling ? flag_checked : 0;
            return true;
        case LoveTrackCommand:
            get_name(p_index, p_text);
            p_flags = 0;
            return true;
        default:
            uBugCheck();
        }
    }

    void execute(t_uint32 p_index, service_ptr_t<service_base> p_callback) override
    {
        switch (p_index) {
        case ToggleScrobblingCommand:
            Config.EnableScrobbling = !Config.EnableScrobbling;
            break;
        case LoveTrackCommand:
            love_current_track();
            break;
        default:
            uBugCheck();
        }
    }

private:
    void love_current_track()
    {
        auto api = playback_control::get();
        if (!api->is_playing()) {
            popup_message::g_show("No track is currently playing", "Love Track");
            return;
        }

        metadb_handle_ptr track;
        if (!api->get_now_playing(track)) {
            popup_message::g_show("Unable to get current track information", "Love Track");
            return;
        }

        file_info_impl info;
        if (!track->get_info(info)) {
            popup_message::g_show("Unable to get track metadata", "Love Track");
            return;
        }

        const char* artist = info.meta_get("ARTIST", 0);
        const char* title = info.meta_get("TITLE", 0);

        if (!artist || !title || strlen(artist) == 0 || strlen(title) == 0) {
            popup_message::g_show("Track is missing artist or title information", "Love Track");
            return;
        }

        auto scrobbleService = standard_api_create_t<ScrobbleService>().get_ptr();
        scrobbleService->LoveTrackAsync(artist, title);
    }
};

mainmenu_commands_factory_t<ScrobbleCommands> g_MainmenuCommandsFactory;

} // namespace
} // namespace foo_scrobble
