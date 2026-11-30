/* Handle a companion command byte ('a'..'j') for a state-3 companion whose
 * per-state flag is still clear: spawn the command's entity, set the flag, play
 * its sound cue where applicable and run the shared music follow-up. */
extern void playSound();
extern void spawnEntity();
extern void playPhaseChangeSound();

struct GameState {
    u8 _p0[0x14EE];
    u8 commandByte;
    u8 _p1[0x14F8 - 0x14EF];
    u32 commandCounter;
};
extern struct GameState gMainWorkspace;

void handleCompanionCommand(void *actor, void *state)
{
    u16 stateKind;
    u8 *flagBytePtr;
    u32 *flagPtr;
    u32 command;
    u32 flag;
    stateKind = *(u16 *)((u8 *)state + 0x2C);
    if (stateKind == 3)
    {
        flagPtr = (u32 *)((u8 *)state + 0xB8);
        flag = *flagPtr;
        flagBytePtr = (u8 *)flagPtr;
        if (flag == 0)
        {
            command = gMainWorkspace.commandByte;
            command -= 0x61;
            if (command <= 9)
            {
                switch (command) {
                case 0:
                    spawnEntity(actor, 0x44, 0x0A, 0x12);
                    *(u32 *)flagBytePtr = 1;
                    playSound(0x141);
                    playPhaseChangeSound();
                    break;
                case 1:
                    spawnEntity(actor, 0x45, 0x0A, 0x12);
                    *(u32 *)flagBytePtr = 1;
                    playSound(0x143);
                    playPhaseChangeSound();
                    break;
                case 2:
                    spawnEntity(actor, 0x47, 0x0A, 0x12);
                    *(u32 *)flagBytePtr = 1;
                    playSound(0x141);
                    playPhaseChangeSound();
                    break;
                case 3:
                case 4:
                case 8:
                    break;
                case 5:
                    spawnEntity(actor, 0x49, 0x0A, 0x12);
                    *(u32 *)flagBytePtr = 1;
                    gMainWorkspace.commandCounter++;
                    playSound(0x148);
                    playPhaseChangeSound();
                    break;
                case 6:
                    spawnEntity(actor, 0x4B, 0x0A, 0x12);
                    *(u32 *)flagBytePtr = 1;
                    playSound(0x14A);
                    playPhaseChangeSound();
                    break;
                case 7:
                    spawnEntity(actor, 0x4D, 0x0A, 0x12);
                    *(u32 *)flagBytePtr = 1;
                    playPhaseChangeSound();
                    break;
                case 9:
                    spawnEntity(actor, 0x52, 0x0A, 0x12);
                    *(u32 *)flagBytePtr = 1;
                    playPhaseChangeSound();
                    break;
                }
            }
        }
    }
}
