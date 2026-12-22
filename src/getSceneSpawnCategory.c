extern u8 gGameStatus[];
/**
 * Reads the 16-bit scene id stored big-endian at gGameStatus+0x94 and maps it to a small
 * spawn-category byte: 3 for scenes 0x504-0x505, 0x514-0x516, 0x711 and 0xB00, 6 for 0x90E, 2 for
 * 0x90F and 0xA10, otherwise the scene id's high byte. The result indexes the one-shot child-spawn
 * flags at gGameStatus+0x9B, so each category spawns its child object only once.
 */
u8 getSceneSpawnCategory(void)
{
  u8 result;
  s32 sceneId;
  s32 limit;
  result = gGameStatus[0x94];
  sceneId = result << 8;
  limit = gGameStatus[0x95];
  sceneId = sceneId + limit;
  limit = 0x711;
  if (sceneId == limit)
  {
    goto set3;
  }
  if (sceneId > limit)
  {
    goto big;
  }
  limit = 0x504;
  if (sceneId < limit)
  {
    goto end;
  }
  limit = limit + 1;
  if (sceneId <= limit)
  {
    goto set3;
  }
  limit = limit + 0x11;
  if (sceneId > limit)
  {
    goto end;
  }
  limit = limit - 2;
  if (sceneId < limit)
  {
    goto end;
  }
  goto set3;
  big:
  limit = 0x90F;

  if (sceneId == limit)
  {
    goto set2;
  }
  if (sceneId > limit)
  {
    goto bigger;
  }
  limit = limit - 1;
  if (sceneId == limit)
  {
    goto set6;
  }
  goto end;
  bigger:
  limit = 0xA1;

  limit = limit << 4;
  if (sceneId == limit)
  {
    goto set2;
  }
  limit = limit + 0xF0;
  if (sceneId != limit)
  {
    goto end;
  }
  set3:
  result = 3;

  goto end;
  set6:
  result = 6;

  goto end;
  set2:
  result = 2;

  end:
  return result;

}

