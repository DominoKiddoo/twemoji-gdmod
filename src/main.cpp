#include <Geode/Geode.hpp>
#include <kx_.custom-emotes-api/CustomEmotes.hpp>
#include <Geode/modify/EmotePickerPopup.hpp>

using namespace geode::prelude;
using namespace CustomEmotes;

std::vector<std::string> sheetNames = {"A", "B", "B2", "C", "C2", "D", "E", "F", "F2", "Flags", "Flags2", "G", "H", "I", "J", "K", "L", "M", "M2", "M3", "M4", "M5", "N", "O", "Other", "P", "P2", "P3", "P4", "R", "S", "S2", "T", "U", "V", "W", "W2", "W3", "W4", "X", "Y", "Z"};

std::vector<std::string> sheetNamesExternal = {"Twemoji - A", "Twemoji - B", "Twemoji - B (2)", "Twemoji - C", "Twemoji - C (2)", "Twemoji - D", "Twemoji - E", "Twemoji - F", "Twemoji - F (2)", "Twemoji - Flags",  "Twemoji - Flags (2)", "Twemoji - G", "Twemoji - H", "Twemoji - I", "Twemoji - J", "Twemoji - K", "Twemoji - L", "Twemoji - M", "Twemoji - M (2)", "Twemoji - M (3)", "Twemoji - M (4)", "Twemoji - M (5)", "Twemoji - N", "Twemoji - O", "Twemoji - Other", "Twemoji - P", "Twemoji - P (2)", "Twemoji - P (3)", "Twemoji - P (4)", "Twemoji - R", "Twemoji - S", "Twemoji - S (2)", "Twemoji - T", "Twemoji - U", "Twemoji - V", "Twemoji - W", "Twemoji - W (2)", "Twemoji - W (3)", "Twemoji - W (4)", "Twemoji - X", "Twemoji - Y", "Twemoji - Z"};

$on_game(Loaded) {
    auto plistPath = fmt::format("{}/{}.plist", Mod::get()->getResourcesDir(), "EmojiSheet");

    CCSpriteFrameCache::sharedSpriteFrameCache()->addSpriteFramesWithFile(plistPath.c_str());



    std::unordered_map<std::string, CustomEmotesContainer*> containers;
    for (size_t i = 0; i < sheetNames.size(); ++i) {
        auto containerResult = CustomEmotesContainer::create(sheetNamesExternal[i]);
        if (containerResult.ok()) {
            containers[sheetNames[i]] = containerResult.unwrap();
        } else {
            log::warn("couldnt create container {} because: {}", sheetNamesExternal[i], containerResult.unwrapErr());
        }
    }

    auto dict = CCDictionary::createWithContentsOfFile(
        fmt::format("{}/{}.plist", Mod::get()->getResourcesDir(), "EmojiSheet").c_str()
    );


    if (dict) {
        auto framesDict = typeinfo_cast<CCDictionary*>(dict->objectForKey("frames"));
        if (framesDict) {
            for (auto [frameName, frameData] : CCDictionaryExt<std::string, CCDictionary*>(framesDict)) {

                
                asp::fs::Path framePath = frameName;

                auto trueName = framePath.filename()->string();
                size_t pos = trueName.find('_');
                std::string containerName = "";
                if (pos != std::string::npos) {
                    containerName = trueName.substr(0, pos).c_str();
                    trueName.erase(0, pos + 1);
                }

                auto it = containers.find(containerName);

                if (it == containers.end()) {
                    geode::log::warn("Container '{}' not found!", containerName);
                    return;
                }
                
                auto value = it->second;
                
                std::string trueStem;
                if (auto stem = framePath.stem()) {
                    trueStem = std::string(*stem);
                    size_t posStem = trueStem.find('_');
                    if (posStem != std::string::npos) {
                        trueStem.erase(0, posStem + 1);
                    }
                }
                
                                
                
                CustomEmoteOptions options {};
                options.color = ccColor3B { 255, 255, 255 };
                options.scale = 1;
                
                auto emoteResult = value->NewEmoteFromSpritesheet(
                    frameName,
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
    
    

};

