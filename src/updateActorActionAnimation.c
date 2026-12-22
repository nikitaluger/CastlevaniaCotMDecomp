extern u8 gMainWorkspace[];
s32 applyAreaEffectBehavior(void *, void *, void *);
void setSpriteScreenPosition(void *, void *);
void sub_080C31E0(void *, void *);
s32 divInt32(s32, s32);
void stepDelayTimer(void *, void *);
void playSound(s32);
/**
 * Updates an actor's current action: runs the actor's area-effect behaviour, then dispatches on the
 * action state byte to animate the sprite and tick the action timer (playing a sound when it expires).
 * Finally copies the scripted screen position into the actor's position buffer, applies it to the
 * sprite and steps the action's delay timer.
 */
void updateActorActionAnimation(void *actor)
{
  u32 tmpWord;
  register void *action;
  register void *actionData;
  register void *sprite;
  register void *posBuf;
  void *anim4;
  action = *((void **) (((u8 *) actor) + 0x6C));
  actionData = ((u8 *) action) + 4;
  sprite = *((void **) (((u8 *) actor) + 0x38));
  posBuf = ((u8 *) action) + 4;
  if (applyAreaEffectBehavior(actor, sprite, actionData) != 0)
  {
    return;
  }
  if (gMainWorkspace[0x14ED] != (*((u8 *) (((u8 *) action) + 0x55))))
  {
    sub_080C31E0(actor, *((void **) (((u8 *) actor) + 0x24)));
    return;
  }
  switch (*((u8 *) (((u8 *) action) + 0x55)))
  {
    case 0x37:
      if (gMainWorkspace[0x173A] != 7)
    {
      sub_080C31E0(actor, *((void **) (((u8 *) actor) + 0x24)));
      return;
    }
      if (((s16) (*((u16 *) (((u8 *) sprite) + 4)))) > 0x100)
    {
      s32 fieldOff;
      s32 divisor;
      void *anim;
      *((u16 *) (((u8 *) sprite) + 4)) = (*((u16 *) (((u8 *) sprite) + 4))) - 0x80;
      *((u16 *) (((u8 *) sprite) + 6)) = (*((u16 *) (((u8 *) sprite) + 6))) + 0x20;
      anim = *((void **) (((u8 *) actionData) + 0x2C));
      fieldOff = 4;
      divisor = *((s16 *) (((u8 *) sprite) + fieldOff));
      *((u16 *) (((u8 *) anim) + 6)) = divInt32(0x1800, divisor);
      anim = *((void **) (((u8 *) actionData) + 0x2C));
      fieldOff = 6;
      divisor = *((s16 *) (((u8 *) sprite) + fieldOff));
      *((u16 *) (((u8 *) anim) + 8)) = divInt32(0x1300, divisor);
    }
      *((u16 *) (((u8 *) sprite) + 2)) = (*((u16 *) (((u8 *) sprite) + 2))) & 0xFFEF;
      *((u16 *) (((u8 *) sprite) + 2)) = (*((u16 *) (((u8 *) sprite) + 2))) | (0x10 & (*((u16 *) ((*((void **) ((*((void **) (((u8 *) actor) + 0x28))) + 0x38))) + 2))));
      *((s32 *) (((u8 *) actionData) + 0x14)) = (*((s32 *) (((u8 *) actionData) + 0x14))) - 1;
      if ((*((s32 *) (((u8 *) actionData) + 0x14))) == 0)
    {
      playSound(0xD9);
      *((s32 *) (((u8 *) actionData) + 0x14)) = 0xA;
    }
      break;

    case 0x39:
      switch (*((volatile s32 *) (((u8 *) actionData) + 0x54)))
    {
      case 0:
      {
        s32 newX = (*((u16 *) (((u8 *) sprite) + 4))) + 0x40;
        *((u16 *) (((u8 *) sprite) + 4)) = newX;
        *((u16 *) (((u8 *) sprite) + 6)) = (*((u16 *) (((u8 *) sprite) + 6))) - 0x40;
        if ((newX << 16) > 0x013F0000)
        {
          *((volatile s32 *) (((u8 *) actionData) + 0x54)) += 1;
        }
        break;
      }

      case 1:
      {
        s32 newX2 = (*((u16 *) (((u8 *) sprite) + 4))) - 0x10;
        *((u16 *) (((u8 *) sprite) + 4)) = newX2;
        *((u16 *) (((u8 *) sprite) + 6)) = (*((u16 *) (((u8 *) sprite) + 6))) + 0x10;
        if ((newX2 << 16) <= 0x01000000)
        {
          *((volatile s32 *) (((u8 *) actionData) + 0x54)) += 1;
        }
        break;
      }

    }

    {
      s32 fieldOff2;
      s32 divisor2;
      void *anim2;
      anim2 = *((void **) (((u8 *) actionData) + 0x2C));
      fieldOff2 = 4;
      divisor2 = *((s16 *) (((u8 *) sprite) + fieldOff2));
      *((u16 *) (((u8 *) anim2) + 6)) = divInt32(0x1200, divisor2);
      anim2 = *((void **) (((u8 *) actionData) + 0x2C));
      fieldOff2 = 6;
      divisor2 = *((s16 *) (((u8 *) sprite) + fieldOff2));
      *((u16 *) (((u8 *) anim2) + 8)) = divInt32(0x1200, divisor2);
    }
      break;

    case 0x3A:
      if (((s16) (*((u16 *) (((u8 *) sprite) + 4)))) > 0x100)
    {
      s32 fieldOff3;
      s32 divisor3;
      void *anim3;
      *((u16 *) (((u8 *) sprite) + 4)) = (*((u16 *) (((u8 *) sprite) + 4))) - 0x40;
      *((u16 *) (((u8 *) sprite) + 6)) = (*((u16 *) (((u8 *) sprite) + 6))) - 0x40;
      anim3 = *((void **) (((u8 *) actionData) + 0x2C));
      fieldOff3 = 4;
      divisor3 = *((s16 *) (((u8 *) sprite) + fieldOff3));
      *((u16 *) (((u8 *) anim3) + 6)) = divInt32(0x1200, divisor3);
      anim4 = *((void **) (((u8 *) actionData) + 0x2C));
      fieldOff3 = 6;
      divisor3 = *((s16 *) (((u8 *) sprite) + fieldOff3));
      *((u16 *) (((u8 *) anim4) + 8)) = divInt32(0x1200, divisor3);
    }
      *((s32 *) (((u8 *) actionData) + 0x14)) = (*((s32 *) (((u8 *) actionData) + 0x14))) - 1;
      if ((*((s32 *) (((u8 *) actionData) + 0x14))) == 0)
    {
      playSound(0xDC);
      *((s32 *) (((u8 *) actionData) + 0x14)) = 0xA;
    }
      break;

    default:
      break;

  }

  {
    u8 *workspace = gMainWorkspace;
    s32 workspaceOff = 0x174C;
    u32 copyWord;
    if (actionData)
    {
      tmpWord = *((u32 *) (workspace + workspaceOff));
      copyWord = tmpWord;
      *((u32 *) (((u8 *) posBuf) + 0)) = copyWord;
      workspaceOff += 4;
      copyWord = *((u32 *) (workspace + workspaceOff));
      *((u32 *) (((u8 *) posBuf) + 4)) = copyWord;
      setSpriteScreenPosition(sprite, posBuf);
      workspace = workspace + 0x18C2; *((u16 *) (((u8 *) sprite) + 0)) = *((u16 *) workspace);
    }
    else
    {
      tmpWord = *((u32 *) (workspace + workspaceOff));
      copyWord = tmpWord;
      *((u32 *) (((u8 *) posBuf) + 0)) = copyWord;
      workspaceOff += 4;
      copyWord = *((u32 *) (workspace + workspaceOff));
      *((u32 *) (((u8 *) posBuf) + 4)) = copyWord;
      setSpriteScreenPosition(sprite, posBuf);
      workspace = workspace + 0x18C2; *((u16 *) (((u8 *) sprite) + 0)) = *((u16 *) workspace);
    }
  }
  stepDelayTimer(((u8 *) actionData) + 0x1C, sprite);
}
