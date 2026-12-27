/*
 * Bountiful: gathering herbs, ore and skins has a chance to pay a little gold.
 * Released under the GNU AGPL v3 license (see LICENSE).
 */

#include "ModBountiful.h"
#include "Chat.h"
#include "Config.h"
#include "GameTime.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"

#include <algorithm>

// The hook runs once per successful gather (an herb or ore node only once per player until it respawns, like the skill-up it belongs to).
// Payout = character level * a random number of copper between CopperPerLevelMin and Max. Nothing is saved except the money itself.

constexpr uint32 MAX_COPPER_PER_LEVEL = 1000000;    // 100 gold per level: keeps a typing error in the config within what a payout can hold

static bool Bountiful_Enable = true;
static uint32 Bountiful_Chance = 15;
static bool Bountiful_Herbalism = true, Bountiful_Mining = true, Bountiful_Skinning = true;
static uint32 Bountiful_CopperMin = 1000, Bountiful_CopperMax = 1500;
static uint32 Bountiful_CooldownSec = 30;

class BountifulConfig : public WorldScript
{
public:
    BountifulConfig() : WorldScript("BountifulConfig", { WORLDHOOK_ON_AFTER_CONFIG_LOAD }) {}

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        Bountiful_Enable = sConfigMgr->GetOption<bool>("Bountiful.Enable", true);
        Bountiful_Chance = std::min<uint32>(100, sConfigMgr->GetOption<uint32>("Bountiful.Chance", 15));
        Bountiful_Herbalism = sConfigMgr->GetOption<bool>("Bountiful.Herbalism", true);
        Bountiful_Mining = sConfigMgr->GetOption<bool>("Bountiful.Mining", true);
        Bountiful_Skinning = sConfigMgr->GetOption<bool>("Bountiful.Skinning", true);
        Bountiful_CopperMin = std::min(MAX_COPPER_PER_LEVEL, sConfigMgr->GetOption<uint32>("Bountiful.CopperPerLevelMin", 1000));
        Bountiful_CopperMax = std::clamp(sConfigMgr->GetOption<uint32>("Bountiful.CopperPerLevelMax", 1500), Bountiful_CopperMin, MAX_COPPER_PER_LEVEL);
        Bountiful_CooldownSec = sConfigMgr->GetOption<uint32>("Bountiful.CooldownSeconds", 30);
    }
};

class BountifulInfo : public DataMap::Base
{
public:
    time_t nextAllowed = 0;
};

class BountifulPlayer : public PlayerScript
{
public:
    BountifulPlayer() : PlayerScript("BountifulPlayer", { PLAYERHOOK_ON_UPDATE_GATHERING_SKILL }) {}

    void OnPlayerUpdateGatheringSkill(Player* player, uint32 skillId, uint32 /*current*/, uint32 /*gray*/, uint32 /*green*/, uint32 /*yellow*/, uint32& /*gain*/) override
    {
        if (!Bountiful_Enable || Bountiful_Chance == 0 || Bountiful_CopperMax == 0 || !player || !player->IsInWorld())
            return;
        if (!((skillId == SKILL_HERBALISM && Bountiful_Herbalism) || (skillId == SKILL_MINING && Bountiful_Mining) || (skillId == SKILL_SKINNING && Bountiful_Skinning)))
            return;

        static std::string const key = "BountifulInfo";
        BountifulInfo* info = player->CustomData.GetDefault<BountifulInfo>(key);
        time_t now = GameTime::GetGameTime().count();
        if (now < info->nextAllowed || urand(1, 100) > Bountiful_Chance)
            return;

        uint32 copper = uint32(player->GetLevel()) * urand(Bountiful_CopperMin, Bountiful_CopperMax);
        if (!copper)
            return;

        if (!player->ModifyMoney(int32(copper)))    // the purse is full, the game says so itself
            return;
        info->nextAllowed = now + Bountiful_CooldownSec;

        uint32 gold = copper / 10000, silver = (copper / 100) % 100, rest = copper % 100;
        std::string text;
        if (gold)
            text += std::to_string(gold) + " gold ";
        if (silver)
            text += std::to_string(silver) + " silver ";
        if (rest || text.empty())
            text += std::to_string(rest) + " copper ";
        text.pop_back();
        ChatHandler(player->GetSession()).PSendSysMessage("Your gathering pays off: {}.", text);
    }
};

void AddBountifulScripts()
{
    new BountifulConfig();
    new BountifulPlayer();
}
