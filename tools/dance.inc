///////////////////////////////////////
#if defined _zm_dance_included
 #endinput
#endif
#define _zm_dance_included
///////////////////////////////////////

// This is the code used in L4D1/L4D2 Zombie Master to make all infected dance.
// https://codeberg.org/gvazdas/l4d2_zombie_master

static ConVar cvar_emotes;

stock void fnemotes_reset()
{
    cvar_emotes = FindConVar("sm_emotes_pcommon");
}

// https://github.com/Ferks-FK/Fortnite-Emotes-Extended
Action ZM_Dance(int client, int args)
{ 
    if (client!=zm_client) return Plugin_Handled;
    if (!fnemotes_ready || !cvar_emotes)
    {
        ReplyToCommand(client,"Fortnite-Emotes-Extended 3.0.0 not installed https://github.com/Ferks-FK/Fortnite-Emotes-Extended");
        return Plugin_Handled;
    }

    // Figure out what ZM wants
    bool self, infected, witch, special, target, useID, stop;
    int amount;
    
    if (args>0)
    {
        int i = 1;
        char buffer[16];
        while (i<=args)
        {
            GetCmdArg(i,buffer,16);
            switch (buffer[0])
            {
                case 'a':
                {
                    self = true;
                    infected = true;
                    witch = true;
                    special = true;
                    target = true;
                }
                case 's':
                {
                    if (!self && strcmp(buffer,"self",false)==0)
                        self = true;
                    else if (!special && strcmp(buffer,"special",false)==0)
                        special = true;
                    else if (!stop && strcmp(buffer,"stop",false)==0)
                        stop = true;
                }
                case 'i':
                {
                    infected = true;
                }
                case 'w':
                {
                    witch = true;
                }
                case 't':
                {
                    target = true;
                }
                default:
                {
                    if (!useID && GetCmdArgIntEx(i,amount))
                        useID = true;
                }
            }
            i += 1;
        }
    }

    if (!self && !infected && !witch && !special && !target)
    {
        if (IsPlayerAlive(client))
            self = true;
        else
            target = true;
    }

    if (stop)
    {
        useID = true;
        amount = 0;
    }

    // Delivery
    if (infected && live_zombie_arr[ZOMBIECLASS_COMMON]>0 && !panic && !ZM_finale_announced && !L4D_IsSurvivalMode())
    {
        if (useID) ServerCommand("sm_dance_infected %d", amount);
        else       ServerCommand("sm_dance_infected");
    }
    if (witch && live_zombie_arr[ZOMBIECLASS_WITCH]>0)
    {
        if (useID) ServerCommand("sm_dance_witch %d", amount);
        else       ServerCommand("sm_dance_witch");
    }
    if (special && specials_frozen && live_SI>0)
    {
        for (int i = 1; i <= MaxClients; i++)
        {
            if (!IsValidClient(i)) continue;
            if (GetClientTeam(i)!=TEAM_INFECTED) continue;
            if (!IsFakeClient(i)) continue;
            if (useID) ServerCommand("sm_dance_entity %d %d", i, amount);
            else       ServerCommand("sm_dance_entity %d",    i);
        }
    }
    if (self && IsPlayerAlive(zm_client))
    {
        if (useID) ServerCommand("sm_dance_entity %d %d", zm_client, amount);
        else       ServerCommand("sm_dance_entity %d",    zm_client);
    }
    if (target)
    {
        int aiment = GetClientAimTarget(client,false);
        if (aiment<=0) aiment = EntRefToEntIndex(entref_lastlook);
        if ( aiment>MaxClients ||
            (specials_frozen && IsValidClient(aiment) && GetClientTeam(aiment)==TEAM_INFECTED && IsFakeClient(aiment)) )
        {
            if (useID) ServerCommand("sm_dance_entity %d %d", aiment, amount);
            else       ServerCommand("sm_dance_entity %d",    aiment);
        }
    }

    return Plugin_Handled;
}