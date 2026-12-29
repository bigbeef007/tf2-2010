//========= Recent achievements strip for the main menu =======================//
#include "cbase.h"
#include <vgui_controls/EditablePanel.h>
#include <vgui_controls/ImagePanel.h>
#include "achievementmgr.h"
#include "baseachievement.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

using namespace vgui;

#define MAX_RECENT_ACHIEVEMENTS 6

// Already defined in tf_hud_mainmenuoverride.cpp: "id,id,id", newest first
extern ConVar tf_recent_achievements;

class CTFRecentAchievementsPanel : public EditablePanel
{
	DECLARE_CLASS_SIMPLE( CTFRecentAchievementsPanel, EditablePanel );

public:
	CTFRecentAchievementsPanel( Panel *pParent, const char *pszName )
		: BaseClass( pParent, pszName )
	{
		for ( int i = 0; i < MAX_RECENT_ACHIEVEMENTS; i++ )
		{
			m_pIcons[i] = new ImagePanel( this, VarArgs( "RecentIcon%d", i ) );
			m_pIcons[i]->SetShouldScaleImage( true );
			m_pIcons[i]->SetVisible( false );
		}
	}

	// Icons are square, as tall as the panel, with a quarter-icon gap
	virtual void PerformLayout() OVERRIDE
	{
		BaseClass::PerformLayout();

		int nSize = GetTall();
		for ( int i = 0; i < MAX_RECENT_ACHIEVEMENTS; i++ )
		{
			m_pIcons[i]->SetBounds( i * ( nSize + nSize / 4 ), 0, nSize, nSize );
		}
	}

	// Only runs while visible; only does work when the list changes
	virtual void OnThink() OVERRIDE
	{
		BaseClass::OnThink();

		IAchievementMgr *pMgr = engine->GetAchievementMgr();
		if ( !pMgr || !Q_strcmp( m_szShown, tf_recent_achievements.GetString() ) )
			return;

		Q_strncpy( m_szShown, tf_recent_achievements.GetString(), sizeof( m_szShown ) );

		CUtlStringList vecIDs;
		V_SplitString( m_szShown, ",", vecIDs );

		int nSlot = 0;
		FOR_EACH_VEC( vecIDs, i )
		{
			if ( nSlot >= MAX_RECENT_ACHIEVEMENTS )
				break;

			CBaseAchievement *pAchievement = pMgr->GetAchievementByID( atoi( vecIDs[i] ) );
			if ( !pAchievement )
				continue;

			// Resolves to materials/vgui/achievements/<name>.vmt
			m_pIcons[nSlot]->SetImage( VarArgs( "achievements/%s", pAchievement->GetName() ) );
			m_pIcons[nSlot]->SetVisible( true );
			nSlot++;
		}

		for ( ; nSlot < MAX_RECENT_ACHIEVEMENTS; nSlot++ )
		{
			m_pIcons[nSlot]->SetVisible( false );
		}
	}

private:
	ImagePanel *m_pIcons[MAX_RECENT_ACHIEVEMENTS];
	char m_szShown[256] = "";
};

DECLARE_BUILD_FACTORY( CTFRecentAchievementsPanel );
