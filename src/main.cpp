#include <Geode/modify/GJBaseGameLayer.hpp>
#include <algorithm>

static const std::set<int> sawblades = {88, 89, 98, 183, 184, 185, 186, 187, 188, 397, 398, 399, 678, 679, 680, 740, 741, 742, 1619, 1620, 1701, 1702, 1703, 1705, 1706, 1707, 1708, 1709, 1710, 1734, 1735, 1736};

using namespace geode::prelude;

CCSprite* jesusChrist = nullptr;

float timeCounter = 0.0;
float hisLastAppearance = -1000.0;

bool isValidImage = false;
bool skipSolidObjects = false;
bool skipInvisibleObjects = false;
bool enabled = false;
bool playLayer = false;
bool levelEditorLayer = false;

int64_t volume = 0;

std::string customSound = "";
std::string customImage = "";

float sensitivity = 2.0f;

bool imageExists = false;
bool soundExists = false;

bool getBoolSetting(const std::string_view key) {
	return Mod::get()->getSettingValue<bool>(key);
}
std::filesystem::path getFileSetting(const std::string_view key) {
	return Mod::get()->getSettingValue<std::filesystem::path>(key);
}
std::string getFileSettingAsString(const std::string_view key) {
	return getFileSetting(key).string();
}
int64_t getIntSetting(const std::string_view key) {
	return Mod::get()->getSettingValue<int64_t>(key);
}
double getDoubleSetting(const std::string_view key) {
	return Mod::get()->getSettingValue<double>(key);
}
bool modEnabled() {
	return enabled;
}
bool isValidSprite(CCNode* obj) {
	return obj && !obj->getUserObject("geode.texture-loader/fallback");
}
bool playLayerEnabled() {
	GJBaseGameLayer* gjbgl = GJBaseGameLayer::get();
	PlayLayer* pl = PlayLayer::get();
	if (!gjbgl || !pl) return false;
	return playLayer && gjbgl == pl;
}
bool levelEditorLayerEnabled() {
	GJBaseGameLayer* gjbgl = GJBaseGameLayer::get();
	LevelEditorLayer* lel = LevelEditorLayer::get();
	if (!gjbgl || !lel) return false;
	return levelEditorLayer && gjbgl == lel;
}
void resetJesus() {
	timeCounter = 0.0;
	hisLastAppearance = -1000.0;
}

class $modify(MyGJBaseGameLayer, GJBaseGameLayer) {
	void jesus() {
		if (!modEnabled() || (!playLayerEnabled() && !levelEditorLayerEnabled())) return;
		CCScene* scene = CCScene::get();
		// A section of this code was copied from https://github.com/NicknameGG/robtop-jumpscare --iliashdz
		// Code has since then been shortened and revised somewhat, but attribution remains here nontheless --raydeeux
		if (!scene->getChildByIDRecursive("jesus"_spr)) {
			if (isValidImage && customImage != "Please choose an image file." && imageExists) jesusChrist = CCSprite::create(customImage.c_str());
			else jesusChrist = CCSprite::create("jesus.png"_spr);
			jesusChrist->setID("jesus"_spr);

			CCSize winSize = CCDirector::get()->getWinSize();
			CCSize jcSize = jesusChrist->getContentSize();
			const float ratio_x = winSize.width / jcSize.width;
			const float ratio_y = winSize.height / jcSize.height;
			jesusChrist->setScale(static_cast<float>(std::max(ratio_x, ratio_y)));
			jesusChrist->setPosition(winSize / 2.f);
			scene->addChild(jesusChrist, 100);
			jesusChrist->setOpacity(0);
		}

		if ((timeCounter < 1.5) || (timeCounter - hisLastAppearance < 0.2)) return;
		hisLastAppearance = timeCounter;

		auto system = FMODAudioEngine::get()->m_system;
		FMOD::Channel* channel;
		FMOD::Sound* sound;
		if (customSound != "Please choose an audio file." && soundExists) system->createSound(customSound.c_str(), FMOD_DEFAULT, nullptr, &sound);
		else system->createSound((Mod::get()->getResourcesDir() / "bell.ogg").string().c_str(), FMOD_DEFAULT, nullptr, &sound);
		system->playSound(sound, nullptr, false, &channel);
		channel->setVolume(volume / 100.0f);

		if (jesusChrist->getActionByTag(23119428)) jesusChrist->stopActionByTag(23119428);

		jesusChrist->setOpacity(255);
		jesusChrist->runAction(CCFadeOut::create(1.0))->setTag(23119428);
	}

	void update(float dt) {
		GJBaseGameLayer::update(dt);
		if (!modEnabled() || (!playLayerEnabled() && !levelEditorLayerEnabled())) return;
		timeCounter += dt;
	}

	void collisionCheckObjects(PlayerObject* player, gd::vector<GameObject*>* objs, int apparentlyNeededForTheForLoopToAvoidCrashing, float v1) {
		GJBaseGameLayer::collisionCheckObjects(player, objs, apparentlyNeededForTheForLoopToAvoidCrashing, v1);
		if (!modEnabled() || (!playLayerEnabled() && !levelEditorLayerEnabled())) return;
		for (int i = 0; i < apparentlyNeededForTheForLoopToAvoidCrashing; i++) {
			GameObject* obj = objs->at(i);
			if (!obj || obj->m_isGroupDisabled) continue;
			if (obj->m_objectType != GameObjectType::Hazard && obj->m_objectType != GameObjectType::AnimatedHazard && obj->m_objectType != GameObjectType::Solid) continue;
			if (obj->m_objectType == GameObjectType::Solid && skipSolidObjects) continue;
			if (skipInvisibleObjects && (obj->m_isHide || obj->getOpacity() < 1)) continue;
			const bool isSawblade = std::binary_search(sawblades.begin(), sawblades.end(), obj->m_objectID);
			const float multiplier = isSawblade ? -2.5f : 2.f; // reduce sawblade hitboxes since the CCRect does not accurately represent the hitbox
			CCRect sensitivityRect = CCRect(obj->getObjectRect().origin - CCPoint(sensitivity, sensitivity), obj->getObjectRect().size + CCPoint(sensitivity * multiplier, sensitivity * multiplier));
			if (player->getObjectRect().intersectsRect(sensitivityRect)) jesus();
		}
	}

	void resetLevelVariables() {
		GJBaseGameLayer::resetLevelVariables();
		resetJesus();
	}

	bool init() {
		if (!GJBaseGameLayer::init()) return false;
		log::info("gjbgl init success");
		if (!modEnabled()) return true;
		log::info("testing for sprite validity");

		resetJesus();
		CCSprite* sprite = CCSprite::create(customImage.c_str());
		isValidImage = sprite;
		log::info("customImage: {}", customImage);
		log::info("isValidImage: {}", isValidImage);
		// code adapted from https://github.com/geode-sdk/DevTools/tree/main/src/pages/Attributes.cpp#L152 --raydeeux
		if (isValidImage) isValidImage = isValidSprite(sprite);
		log::info("isValidImage: {}", isValidImage);
		if (sprite) sprite->release();

		return true;
	}
};

$on_mod(Loaded) {
	Mod::get()->setLoggingEnabled(getBoolSetting("logging"));
	skipSolidObjects = getBoolSetting("skipSolidObjects");
	skipInvisibleObjects = getBoolSetting("skipInvisibleObjects");
	enabled = getBoolSetting("enabled");
	playLayer = getBoolSetting("playLayer");
	levelEditorLayer = getBoolSetting("levelEditorLayer");
	volume = getIntSetting("volume");
	customSound = getFileSettingAsString("customSound");
	soundExists = std::filesystem::exists(customSound);
	customImage = getFileSettingAsString("customImage");
	imageExists = std::filesystem::exists(customImage);
	sensitivity = getDoubleSetting("sensitivity");

	listenForAllSettingChanges([](std::shared_ptr<SettingV3> setting){
		skipSolidObjects = getBoolSetting("skipSolidObjects");
		skipInvisibleObjects = getBoolSetting("skipInvisibleObjects");
		enabled = getBoolSetting("enabled");
		playLayer = getBoolSetting("playLayer");
		levelEditorLayer = getBoolSetting("levelEditorLayer");
		volume = getIntSetting("volume");
		customSound = getFileSettingAsString("customSound");
		soundExists = std::filesystem::exists(customSound);
		if (!soundExists && customSound != "Please choose an audio file.") {
			log::info("customSound not found: {}", customSound);
			FLAlertLayer::create("Your sound is missing!", fmt::format("<cl>{}</c> does not exist!\n\n<cy>Please choose another sound instead.</c>", customSound), "OK")->show();
			customSound = "Please choose an audio file.";
		}
		customImage = getFileSettingAsString("customImage");
		imageExists = std::filesystem::exists(customImage);
		if (!imageExists && customImage != "Please choose an image file.") {
			log::info("customImage not found: {}", customImage);
			FLAlertLayer::create("Your image is missing!", fmt::format("<cl>{}</c> does not exist!\n\n<cy>Please choose another image instead.</c>", customImage), "OK")->show();
			customImage = "Please choose an image file.";
		}
		sensitivity = getDoubleSetting("sensitivity");
		Mod::get()->setLoggingEnabled(getBoolSetting("logging"));
	});
	listenForSettingChanges("sensitivity", [](double sensitivity) {
		if (!Mod::get()->setSavedValue<bool>("shownSensitivityWarning", true)) FLAlertLayer::create("Hey there!", "Sensitivity settings are not 100% accurate with sawblades, and probably won't ever be in the future.\n<cl>Thanks for understanding! :)</c>", "I understand")->show();
	});
}