#include <Geode/Geode.hpp>
#include <kx_.custom-emotes-api/CustomEmotes.hpp>
#include <Geode/modify/EmotePickerPopup.hpp>

using namespace geode::prelude;
using namespace CustomEmotes;

std::vector<std::string> sheetNames = {"TwemojiA", "TwemojiB", "TwemojiBTwo", "TwemojiC", "TwemojiCTwo", "TwemojiD", "TwemojiE", "TwemojiF", "TwemojiFTwo", "TwemojiFlags", "TwemojiFlags2", "TwemojiG", "TwemojiH", "TwemojiI", "TwemojiJ", "TwemojiK", "TwemojiL", "TwemojiM", "TwemojiMTwo", "TwemojiMThree", "TwemojiMFour", "TwemojiMFive", "TwemojiN", "TwemojiO", "TwemojiOther", "TwemojiP", "TwemojiPTwo", "TwemojiPThree", "TwemojiPFour", "TwemojiR", "TwemojiS", "TwemojiSTwo", "TwemojiT", "TwemojiU", "TwemojiV", "TwemojiW", "TwemojiWTwo", "TwemojiWThree", "TwemojiWFour", "TwemojiX", "TwemojiY", "TwemojiZ"};

std::vector<std::string> sheetNamesExternal = {"Twemoji - A", "Twemoji - B", "Twemoji - B (2)", "Twemoji - C", "Twemoji - C (2)", "Twemoji - D", "Twemoji - E", "Twemoji - F", "Twemoji - F (2)", "Twemoji - Flags",  "Twemoji - Flags (2)", "Twemoji - G", "Twemoji - H", "Twemoji - I", "Twemoji - J", "Twemoji - K", "Twemoji - L", "Twemoji - M", "Twemoji - M (2)", "Twemoji - M (3)", "Twemoji - M (4)", "Twemoji - M (5)", "Twemoji - N", "Twemoji - O", "Twemoji - Other", "Twemoji - P", "Twemoji - P (2)", "Twemoji - P (3)", "Twemoji - P (4)", "Twemoji - R", "Twemoji - S", "Twemoji - S (2)", "Twemoji - T", "Twemoji - U", "Twemoji - V", "Twemoji - W", "Twemoji - W (2)", "Twemoji - W (3)", "Twemoji - W (4)", "Twemoji - X", "Twemoji - Y", "Twemoji - Z"};

$on_game(Loaded) {

    auto containerResult = CustomEmotesContainer::create("test");
    CustomEmotesContainer* container = containerResult.unwrap();
    if (!containerResult.ok()) return;
    CustomEmoteOptions options {};
    options.color = ccColor3B { 255, 255, 255 };
    options.scale = 1;
    
    auto emoteResult = container->NewEmoteFromSpritesheet(
        fmt::format("{}{}", ""_spr, "abacus.png"_spr),
        "testtesttesttest",
        options
    );

    if (!emoteResult.ok()) {
        log::warn("twemoji could not be created. Reason: {}", emoteResult.unwrapErr());
    }

    /*
    for (int i = 0; i < std::size(sheetNames); i++) {
        auto dict = CCDictionary::createWithContentsOfFile(
            fmt::format("{}/{}.plist", Mod::get()->getResourcesDir(), sheetNames[i]).c_str()
        );

        auto containerResult = CustomEmotesContainer::create(sheetNamesExternal[i]);
        CustomEmotesContainer* container = containerResult.unwrap();
        if (!containerResult.ok()) return;

        if (dict) {
            auto framesDict = typeinfo_cast<CCDictionary*>(dict->objectForKey("frames"));
            if (framesDict) {
                for (auto [frameName, frameData] : CCDictionaryExt<std::string, CCDictionary*>(framesDict)) {

                    asp::fs::Path framePath = frameName;
                    auto trueName = framePath.filename()->string();
                    std::string trueStem(*framePath.stem());

                    
                    
                    CustomEmoteOptions options {};
                    options.color = ccColor3B { 255, 255, 255 };
                    options.scale = 1;
                    
                    auto emoteResult = container->NewEmoteFromSpritesheet(
                        fmt::format("{}{}", ""_spr, trueName),
                        trueStem,
                        options
                    );

                    if (!emoteResult.ok()) {
                        log::warn("twemoji could not be created. Reason: {}", emoteResult.unwrapErr());
                    }


                }
            } else {
                log::info("no frames dict");
            }
        }
    }
    */

};

// refresh the picker on load to make sure that the emojis arent viewed glitched
class $modify(FixEmoteLayoutPopup, EmotePickerPopup) {
    void show() {
        EmotePickerPopup::show();

        Ref<EmotePickerPopup> self = this;
        queueInMainThread([self] {
            if (!self || !self->m_mainLayer) return;
            auto searchInput = typeinfo_cast<geode::TextInput*>(self->m_mainLayer->getChildByID("kx_.better-emote-picker/search-bar"));
            if (searchInput) {
                searchInput->setString(searchInput->getString(), true);
            }
        });
    }
};