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

	// Only runs while visible; checks once a second and only redraws when the list changes
	virtual void OnThink() OVERRIDE
	{
		BaseClass::OnThink();

		if ( engine->Time() < m_flNextCheck )
			return;
		m_flNextCheck = engine->Time() + 1.0f;

		IAchievementMgr *pMgr = engine->GetAchievementMgr();
		if ( !pMgr )
			return;

		CUtlVector<CBaseAchievement *> vecShow;

		CUtlStringList vecIDs;
		V_SplitString( tf_recent_achievements.GetString(), ",", vecIDs );
		FOR_EACH_VEC( vecIDs, i )
		{
			CBaseAchievement *pAchievement = dynamic_cast<CBaseAchievement *>( pMgr->GetAchievementByID( atoi( vecIDs[i] ) ) );
			if ( pAchievement && pAchievement->IsAchieved() && vecShow.Count() < MAX_RECENT_ACHIEVEMENTS )
			{
				vecShow.AddToTail( pAchievement );
			}
		}

		while ( vecShow.Count() < MAX_RECENT_ACHIEVEMENTS )
		{
			CBaseAchievement *pBest = NULL;
			for ( int i = 0; i < pMgr->GetAchievementCount(); i++ )
			{
				CBaseAchievement *pAchievement = dynamic_cast<CBaseAchievement *>( pMgr->GetAchievementByIndex( i ) );
				if ( !pAchievement || !pAchievement->IsAchieved() || vecShow.HasElement( pAchievement ) )
					continue;

				if ( !pBest || pAchievement->GetUnlockTime() > pBest->GetUnlockTime() )
				{
					pBest = pAchievement;
				}
			}

			if ( !pBest )
				break;

			vecShow.AddToTail( pBest );
		}

		for ( int i = 0; i < MAX_RECENT_ACHIEVEMENTS; i++ )
		{
			if ( i < vecShow.Count() )
			{
				m_pIcons[i]->SetImage( VarArgs( "achievements/%s", vecShow[i]->GetName() ) );
			}
			m_pIcons[i]->SetVisible( i < vecShow.Count() );
		}
	}

private:
	ImagePanel *m_pIcons[MAX_RECENT_ACHIEVEMENTS];
	float m_flNextCheck = 0.f;
};

DECLARE_BUILD_FACTORY( CTFRecentAchievementsPanel );
