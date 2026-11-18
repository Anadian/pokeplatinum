#!/usr/bin/env python3
"""Insert the transform-24 visible-grid and bonus/Clefairy transition logs."""

import argparse
import os

REPO = "/home/cameron/dev/pokeplatinum"

GRID_LOG = '''    LOG("SYMBOLDBG GRID spin=%u state=%u flags=0x%X lucky=%u hasWin=%u bonus=%u",
        overlayState->spinCount, overlayState->state,
        overlayState->symbolSelectionFlags, overlayState->luckyStopActive,
        overlayState->hasWin, overlayState->isBonusSpin);
    LOG("SYMBOLDBG GRID spin=%u reel=0 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3));
    LOG("SYMBOLDBG GRID spin=%u reel=1 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3));
    LOG("SYMBOLDBG GRID spin=%u reel=2 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3));
'''

CLEFAIRY_LOG = '''    LOG("CLEFAIRYDBG TRANSITION old=%u new=%u variant=%u playState=%u bonusSpin=%u bonusWin=%u bonusMiss=%u",
        v0->state, state, v0->variant,
        v0->overlayState ? v0->overlayState->state : 0,
        v0->overlayState ? v0->overlayState->isBonusSpin : 0,
        v0->overlayState ? v0->overlayState->bonusWinFlag : 0,
        v0->overlayState ? v0->overlayState->bonusMissFlag : 0);
'''

REPLACEMENTS = [
    (
        "src/overlay101/ov101_021D1A28.c",
        """static int SlotsMinigame_PlayState_EvaluatePaylines(Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetWinningLines(overlayState, overlayState->symbolSelectionFlags, &overlayState->winningLines);

    overlayState->winningSymbol = v0;""",
        """static int SlotsMinigame_PlayState_EvaluatePaylines(Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetWinningLines(overlayState, overlayState->symbolSelectionFlags, &overlayState->winningLines);

""" + GRID_LOG + """
    overlayState->winningSymbol = v0;""",
    ),
    (
        "src/overlay101/ov101_021D1A28.c",
        """static int SlotsMinigame_PlayState_EvaluateThreeCoinPaylines(Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetWinningLines(overlayState, overlayState->symbolSelectionFlags, &overlayState->winningLines);

    overlayState->winningSymbol = v0;""",
        """static int SlotsMinigame_PlayState_EvaluateThreeCoinPaylines(Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetWinningLines(overlayState, overlayState->symbolSelectionFlags, &overlayState->winningLines);

""" + GRID_LOG + """
    overlayState->winningSymbol = v0;""",
    ),
    (
        "src/overlay101/ov101_021D1A28.c",
        """static int SlotsMinigame_PlayState_EvaluateBonusPayline(Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetMiddleLineWin(overlayState, overlayState->symbolSelectionFlags, &overlayState->winningLines);

    overlayState->winningSymbol = v0;""",
        """static int SlotsMinigame_PlayState_EvaluateBonusPayline(Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetMiddleLineWin(overlayState, overlayState->symbolSelectionFlags, &overlayState->winningLines);

""" + GRID_LOG + """
    overlayState->winningSymbol = v0;""",
    ),
    (
        "src/overlay101/ov101_021D1A28.c",
        """static int SlotsMinigame_PlayState_StartBonus(Overlay101State *overlayState)
{
    SlotsMinigame_InitBonusDisplays(overlayState);

    overlayState->bonusPayoutCounter = 0;""",
        """static int SlotsMinigame_PlayState_StartBonus(Overlay101State *overlayState)
{
    SlotsMinigame_InitBonusDisplays(overlayState);

    LOG("BONUSDBG START rounds=%u remaining=%u payoutCounter=%u payout=%u",
        overlayState->bonusRounds, overlayState->remainingBonusSpins,
        overlayState->bonusPayoutCounter, overlayState->bonusPayout);

    overlayState->bonusPayoutCounter = 0;""",
    ),
    (
        "src/overlay101/ov101_021D1A28.c",
        """static int SlotsMinigame_PlayState_InitBonusSpin(Overlay101State *overlayState)
{
    overlayState->remainingBonusSpins--;""",
        """static int SlotsMinigame_PlayState_InitBonusSpin(Overlay101State *overlayState)
{
    LOG("BONUSDBG INITSPIN remaining=%u payout=%u payoutCounter=%u",
        overlayState->remainingBonusSpins, overlayState->bonusPayout,
        overlayState->bonusPayoutCounter);

    overlayState->remainingBonusSpins--;""",
    ),
    (
        "src/overlay101/ov101_021D1A28.c",
        """    overlayState->symbolSelectionFlags = (1 << 0);
    overlayState->luckyStopActive = 1;
    overlayState->hasWin = 1;

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);""",
        """    overlayState->symbolSelectionFlags = (1 << 0);
    overlayState->luckyStopActive = 1;
    overlayState->hasWin = 1;

    LOG("BONUSDBG STARTSPIN winFlag=%u missFlag=%u inputVariant=%u flags=0x%X lucky=%u",
        overlayState->bonusWinFlag, overlayState->bonusMissFlag,
        overlayState->inputSequenceVariant, overlayState->symbolSelectionFlags,
        overlayState->luckyStopActive);

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);""",
    ),
    (
        "src/overlay101/ov101_021D1A28.c",
        """        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_Y);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == 0) {
            overlayState->hasWin = 0;
            overlayState->luckyStopActive = 0;
        }""",
        """        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_Y);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == 0) {
            overlayState->hasWin = 0;
            overlayState->luckyStopActive = 0;
            LOG("BONUSDBG INPUT wrong reel=0 buttons=%u,%u,%u input=%u,%u,%u flags=0x%X lucky=%u",
                overlayState->buttonStates[0], overlayState->buttonStates[1],
                overlayState->buttonStates[2], overlayState->inputSequence[0],
                overlayState->inputSequence[1], overlayState->inputSequence[2],
                overlayState->symbolSelectionFlags, overlayState->luckyStopActive);
        }""",
    ),
    (
        "src/overlay101/ov101_021D1A28.c",
        """        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_B);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == 0) {
            overlayState->hasWin = 0;
            overlayState->luckyStopActive = 0;
        }""",
        """        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_B);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == 0) {
            overlayState->hasWin = 0;
            overlayState->luckyStopActive = 0;
            LOG("BONUSDBG INPUT wrong reel=1 buttons=%u,%u,%u input=%u,%u,%u flags=0x%X lucky=%u",
                overlayState->buttonStates[0], overlayState->buttonStates[1],
                overlayState->buttonStates[2], overlayState->inputSequence[0],
                overlayState->inputSequence[1], overlayState->inputSequence[2],
                overlayState->symbolSelectionFlags, overlayState->luckyStopActive);
        }""",
    ),
    (
        "src/overlay101/ov101_021D1A28.c",
        """        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_A);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == 0) {
            overlayState->hasWin = 0;
            overlayState->luckyStopActive = 0;
        }""",
        """        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_A);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == 0) {
            overlayState->hasWin = 0;
            overlayState->luckyStopActive = 0;
            LOG("BONUSDBG INPUT wrong reel=2 buttons=%u,%u,%u input=%u,%u,%u flags=0x%X lucky=%u",
                overlayState->buttonStates[0], overlayState->buttonStates[1],
                overlayState->buttonStates[2], overlayState->inputSequence[0],
                overlayState->inputSequence[1], overlayState->inputSequence[2],
                overlayState->symbolSelectionFlags, overlayState->luckyStopActive);
        }""",
    ),
    (
        "src/overlay101/ov101_021D1A28.c",
        """static int SlotsMinigame_PlayState_ResolveBonusChance(Overlay101State *overlayState)
{
    SlotsMinigame_RandUnderflowedByWeight v0;

    SlotsMinigame_ReduceChanceThreshold(overlayState);""",
        """static int SlotsMinigame_PlayState_ResolveBonusChance(Overlay101State *overlayState)
{
    SlotsMinigame_RandUnderflowedByWeight v0;

    LOG("BONUSDBG CHANCE threshold=%u missFlag=%u winFlag=%u chanceFailed=%u",
        overlayState->winChanceThreshold, overlayState->bonusMissFlag,
        overlayState->bonusWinFlag, overlayState->bonusChanceFailed);

    SlotsMinigame_ReduceChanceThreshold(overlayState);""",
    ),
    (
        "src/overlay101/ov101_021D1A28.c",
        """static int SlotsMinigame_PlayState_FinishBonus(Overlay101State *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == 0) {
        return 0;
    }

    if (overlayState->bonusPayoutCounter > overlayState->bonusRounds) {""",
        """static int SlotsMinigame_PlayState_FinishBonus(Overlay101State *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == 0) {
        return 0;
    }

    LOG("BONUSDBG FINISH rounds=%u payoutCounter=%u remaining=%u totalPayout=%u",
        overlayState->bonusRounds, overlayState->bonusPayoutCounter,
        overlayState->remainingBonusSpins, overlayState->totalPayout);

    if (overlayState->bonusPayoutCounter > overlayState->bonusRounds) {""",
    ),
    (
        "src/overlay101/ov101_021D59AC.c",
        """    SlotsMinigame_Play_ClefairyContext *v0 = OverworldAnimManager_GetFuncsContext(clefairyManager);

    v0->state = state;""",
        """    SlotsMinigame_Play_ClefairyContext *v0 = OverworldAnimManager_GetFuncsContext(clefairyManager);

""" + CLEFAIRY_LOG + """
    v0->state = state;""",
    ),
]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()

    for rel, old, new in REPLACEMENTS:
        path = os.path.join(REPO, rel)
        with open(path, "r", encoding="utf-8", newline="") as f:
            text = f.read()
        count = text.count(old)
        if count != 1:
            raise SystemExit(f"{rel}: anchor occurs {count} times, expected 1")
        print(f"{rel}: replacing 1 anchor")
        if args.apply:
            text = text.replace(old, new, 1)
            with open(path, "w", encoding="utf-8", newline="") as f:
                f.write(text)

    if not args.apply:
        print("dry run; pass --apply to write")


if __name__ == "__main__":
    main()
