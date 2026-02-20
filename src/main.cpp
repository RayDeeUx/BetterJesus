/*
- In other news, Jesus has grown cranky over the one singular BFDI-addicted buffoon who repeatedly attempted to manipulate His likeness for self-satisfaction, and tried to use His name in vain.
  - To make matters worse, Jesus had to deal with this buffoonery *twice* from *the same individual* on *two separate occasions* within *the same calendar year*.
  - Despite transcending the concept of money, Jesus would like twenty-seven million, five hundred and thirty-one thousand, six hundred and thirteen Argentine pesos paid in emotional damages.
  - He would prefer it if this singular individual stopped stealing His hard work without giving proper credit or without making significant changes beyond slapping on a new coat of paint.
*/
#include <prevter.imageplus/include/api.hpp>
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

std::string customSound;
std::string customImage;

float sensitivity = 2.0f;

bool imageExists = false;
bool soundExists = false;

float delayTime = 0.0f;
float fadeOutTime = 1.0f;
float playbackSpeed = 1.0f;
float timeBetweenAppearances = 0.2f;
float timeBeforeFirstAppearance = 1.5f;

FMOD::Channel* channel;

bool getBoolSetting(const std::string_view key) {
	return Mod::get()->getSettingValue<bool>(key);
}
std::filesystem::path getFileSetting(const std::string_view key) {
	return Mod::get()->getSettingValue<std::filesystem::path>(key);
}
std::string getFileSettingAsString(const std::string_view key) {
	return geode::utils::string::pathToString(getFileSetting(key));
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
	static CCSprite* createWithFile(const char* path) {
		auto* ret = new CCSprite();
		if (ret && ret->initWithFile(path)) {
			ret->autorelease();
			return ret;
		}
		delete ret;
		return nullptr;
	}

	void updateJesus(float) {
		if (imgp::AnimatedSprite* animJesusChrist = imgp::AnimatedSprite::from(jesusChrist); animJesusChrist && animJesusChrist->isAnimated()) {
			if (animJesusChrist->isPaused()) return;
			if (animJesusChrist->getCurrentFrame() < animJesusChrist->getFrameCount() - 2) return;
			animJesusChrist->pause();
			animJesusChrist->setCurrentFrame(animJesusChrist->getFrameCount() - 1);
			animJesusChrist->runAction(CCFadeOut::create(fadeOutTime))->setTag(23119428);
		}
	}

	void appearAndPlaySound() {
		hisLastAppearance = timeCounter;
		if (jesusChrist) jesusChrist->setOpacity(255);
		auto system = FMODAudioEngine::get()->m_system;
		FMOD::Sound* sound;
		if (customSound != "Please choose an audio file." && soundExists) system->createSound(customSound.c_str(), FMOD_DEFAULT, nullptr, &sound);
		else system->createSound(geode::utils::string::pathToString(Mod::get()->getResourcesDir() / "bell.ogg").c_str(), FMOD_DEFAULT, nullptr, &sound);
		system->playSound(sound, nullptr, false, &channel);
		channel->setVolume(static_cast<float>(volume) / 100.0f);
	}

	void jesus() {
		if (!modEnabled() || (!playLayerEnabled() && !levelEditorLayerEnabled())) return;
		CCScene* scene = CCScene::get();
		// A section of this code was copied from https://github.com/NicknameGG/robtop-jumpscare --iliashdz
		// Code has since then been shortened and revised somewhat, but attribution remains here nontheless --raydeeux
		if (!scene->getChildByIDRecursive("jesus"_spr)) {
			if (isValidImage && customImage != "Please choose an image file." && imageExists) jesusChrist = MyGJBaseGameLayer::createWithFile(customImage.c_str());
			else jesusChrist = MyGJBaseGameLayer::createWithFile("jesus.png"_spr);
			if (!jesusChrist) return;
			jesusChrist->setID("jesus"_spr);

			const CCSize winSize = CCDirector::get()->getWinSize();
			const CCSize jcSize = jesusChrist->getContentSize();
			jesusChrist->setScale(std::max(winSize.width / jcSize.width, winSize.height / jcSize.height));
			// jesusChrist->setScale(.5); // DO NOT PUSH THIS TO PROD
			jesusChrist->setPosition(winSize / 2.f);
			scene->addChild(jesusChrist, 100);
			jesusChrist->setOpacity(0);
			if (imgp::AnimatedSprite::from(jesusChrist)->isAnimated()) jesusChrist->schedule(schedule_selector(MyGJBaseGameLayer::updateJesus));
		}

		if ((timeCounter < timeBeforeFirstAppearance) || (timeCounter - hisLastAppearance < timeBetweenAppearances)) return;

		if (jesusChrist->getActionByTag(23119428)) {
			jesusChrist->stopActionByTag(23119428);
			bool tempBool = false;
			if (channel->isPlaying(&tempBool)) channel->stop();
		}

		if (imgp::AnimatedSprite* animJesusChrist = imgp::AnimatedSprite::from(jesusChrist); animJesusChrist && animJesusChrist->isAnimated()) {
			if (animJesusChrist->getOpacity() == 255) return;
			animJesusChrist->stop();
			animJesusChrist->setCurrentFrame(0);
			animJesusChrist->setPlaybackSpeed(playbackSpeed);
			animJesusChrist->setForceLoop(std::make_optional<bool>(false));
			animJesusChrist->play();
			MyGJBaseGameLayer::appearAndPlaySound();
		} else {
			MyGJBaseGameLayer::appearAndPlaySound();
			jesusChrist->runAction(CCSequence::create(CCDelayTime::create(delayTime), CCFadeOut::create(fadeOutTime), nullptr))->setTag(23119428);
		}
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
			if (!obj || obj == this->m_anticheatSpike || obj->m_isGroupDisabled) continue;
			if (obj->m_objectType != GameObjectType::Hazard && obj->m_objectType != GameObjectType::AnimatedHazard && obj->m_objectType != GameObjectType::Solid) continue;
			if (obj->m_objectType == GameObjectType::Solid && skipSolidObjects) continue;
			if (skipInvisibleObjects && (obj->m_isHide || obj->getOpacity() < 1)) continue;
			const bool isSawblade = std::binary_search(sawblades.begin(), sawblades.end(), obj->m_objectID);
			const float multiplier = isSawblade ? -2.5f : 2.f; // reduce sawblade hitboxes since the CCRect does not accurately represent the hitbox
			CCRect sensitivityRect = CCRect(obj->getObjectRect().origin - CCPoint(sensitivity, sensitivity), obj->getObjectRect().size + CCPoint(sensitivity * multiplier, sensitivity * multiplier));
			if (player->getObjectRect().intersectsRect(sensitivityRect)) return MyGJBaseGameLayer::jesus();
		}
	}

	void resetLevelVariables() {
		GJBaseGameLayer::resetLevelVariables();
		resetJesus();
	}

	bool init() {
		if (!GJBaseGameLayer::init()) return false;
		if (!modEnabled()) return true;

		resetJesus();
		CCSprite* sprite = MyGJBaseGameLayer::createWithFile(customImage.c_str());
		isValidImage = sprite;
		// code adapted from https://github.com/geode-sdk/DevTools/tree/main/src/pages/Attributes.cpp#L152 --raydeeux
		if (isValidImage) isValidImage = isValidSprite(sprite);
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
	sensitivity = std::clamp<float>(static_cast<float>(getDoubleSetting("sensitivity")), 0.f, 10.f);
	delayTime = std::clamp<float>(static_cast<float>(getDoubleSetting("delayTime")), 0.f, 10.f);
	fadeOutTime = std::clamp<float>(static_cast<float>(getDoubleSetting("fadeOutTime")), 0.f, 10.f);
	playbackSpeed = std::clamp<float>(static_cast<float>(getDoubleSetting("playbackSpeed")), .01f, 16.f);
	timeBetweenAppearances = std::clamp<float>(static_cast<float>(getDoubleSetting("timeBetweenAppearances")), .2f, 10.f);
	timeBeforeFirstAppearance = std::clamp<float>(static_cast<float>(getDoubleSetting("timeBeforeFirstAppearance")), 0.f, 10.f);

	listenForAllSettingChanges([](std::string_view, const std::shared_ptr<SettingV3>&) {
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
		sensitivity = std::clamp<float>(static_cast<float>(getDoubleSetting("sensitivity")), 0.f, 10.f);
		delayTime = std::clamp<float>(static_cast<float>(getDoubleSetting("delayTime")), 0.f, 10.f);
		fadeOutTime = std::clamp<float>(static_cast<float>(getDoubleSetting("fadeOutTime")), 0.f, 10.f);
		playbackSpeed = std::clamp<float>(static_cast<float>(getDoubleSetting("playbackSpeed")), .01f, 16.f);
		timeBetweenAppearances = std::clamp<float>(static_cast<float>(getDoubleSetting("timeBetweenAppearances")), .2f, 10.f);
		timeBeforeFirstAppearance = std::clamp<float>(static_cast<float>(getDoubleSetting("timeBeforeFirstAppearance")), 0.f, 10.f);
		Mod::get()->setLoggingEnabled(getBoolSetting("logging"));
	});
	listenForSettingChanges<double>("sensitivity", [](double sensitivity) {
		if (!Mod::get()->setSavedValue<bool>("shownSensitivityWarning", true)) FLAlertLayer::create("Hey there!", "Sensitivity settings are not 100% accurate with sawblades, and probably won't ever be in the future.\n<cl>Thanks for understanding! :)</c>", "I understand")->show();
	});
}