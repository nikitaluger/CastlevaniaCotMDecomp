extern struct FixedEffectWorkspace gMainWorkspace;
extern u8 gCameraState[];
extern u8 gSpriteAnimDataTable[];
extern u8 *allocSpriteObject(void);
extern s32 allocWorkSlot(u8 *, s32, s32, s32);
extern s32 findKindIndex(s32);
extern void updateKind87EffectSprite(void *);
extern void _call_via_r1(u8 *, s32);

/* Address of the 32-bit parameter word in the per-kind animation table. */
inline static u8 *kindParamPtr(u8 *table, struct FixedEffectState *state)
{
  s32 off = state->kind * 0xC;
  table += 4;
  return table + off;
}

/*
 * Allocates and initializes the sprite and work state for the kind-0x87
 * effect: graphics/animation setup, camera-relative position, horizontal
 * flip from the variant, and the per-frame update handler. Calls the saved
 * handler on any allocation failure.
 */
void spawnKind87FixedEffectSprite(struct FixedEffectEntity *entity)
{
  struct FixedEffectState *state;
  struct EffectSpriteObject *sprite;
  u8 *cameraState;
  s32 animSlot;
  u32 spriteAttr;
  sprite = allocSpriteObject();
  if (sprite == NULL)
  {
    _call_via_r1((u8 *) entity, *((s32 *) (((u8 *) entity) + 0x24)));
    return;
  }
  entity->sprite = sprite;
  allocWorkSlot((u8 *) entity, 0, 0x34, 0);
  if (entity->state == NULL)
  {
    _call_via_r1((u8 *) entity, *((s32 *) (((u8 *) entity) + 0x24)));
    return;
  }
  state = entity->state;
  state->kind = SPRITE_KIND_KIND87_EFFECT;
  state->f18 = 1;
  state->worldX = entity->posX << 16;
  state->worldY = entity->posY << 16;
  animSlot = findKindIndex(SPRITE_KIND_KIND87_EFFECT);
  state->animSlot = animSlot;
  if ((animSlot << 16) < 0)
  {
    _call_via_r1((u8 *) entity, *((s32 *) (((u8 *) entity) + 0x24)));
    return;
  }
  spriteAttr = ((sprite->attrs0 & 0xC00) | (((state->animSlot << 6) + 0x200) | ((animSlot + 8) << 12)));
  sprite->attrs0 = spriteAttr;
  sprite->attrs0 = spriteAttr | gMainWorkspace.gfxFlags;
  sprite->gfxId = ATTACK_EFFECT_GFX_ID;
  cameraState = (u8 *) (&gCameraState);
  {
    {
      u32 k = 0x1278;
      sprite->screenX = state->worldX - (((*((u32 *) ((cameraState + k) + ((gMainWorkspace.frameCounter + 1) << 6)))) + 0x8000) & 0xFFFF0000);
    }
  }
  {
    {
      u32 k = 0x127C;
      sprite->screenY = state->worldY - (((*((u32 *) ((cameraState + k) + ((gMainWorkspace.frameCounter + 1) << 6)))) + 0xFFFF8000) & 0xFFFF0000);
    }
  }
  if (entity->effectParam < 0)
  {
    sprite->attrs1 &= 0xFFEF;
  }
  else
  {
    sprite->attrs1 |= 0x10;
  }
  sprite->kindParam = *((u32 *) kindParamPtr((u8 *) gSpriteAnimDataTable, state));
  sprite->animStep = 7;
  sprite->attrs0 = (sprite->attrs0 & 0xFFF) | 0xD000;
  entity->flags |= 0x1000;
  entity->flags |= 0x800;
  entity->scriptStep = 0;
  *((u32 *) (((u8 *) entity) + 0x14)) = (u32) updateKind87EffectSprite;
}
