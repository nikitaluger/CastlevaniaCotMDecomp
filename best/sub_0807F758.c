extern unsigned char gGameStatus[];
extern unsigned char gMainWorkspace[];
extern unsigned char gCameraState[];
int applyAreaEffectBehavior(void *, void *, void *);
void setDirectionVector(void *, unsigned char);
void setSpriteScreenPosition(void *, void *);
void *spawnVariant2Effect(int, int, unsigned short);
void sub_08003D40(void *, void *);
int stepDelayTimer(void *, void *);
void startEffectTimer(void *, int, void *);
void invokeScriptStep(void *, void *, void *);
volatile unsigned int sub_0807F758(void *entity)
{
  unsigned char *ws;
  unsigned char *work;
  unsigned char *state;
  void *sprite;
  unsigned char *status;
  int v;
  int *p;
  int val;
  int n;
  int m;
  int __repair_phase_m;
  work = *((unsigned char **) (((unsigned char *) entity) + 0x6C));
  state = work + 4;
  sprite = *((void **) (((unsigned char *) entity) + 0x38));
  ws = gMainWorkspace;
  if (applyAreaEffectBehavior(entity, sprite, state) != 0)
  {
    goto end;
  }
  *((int *) (state + 0x10)) += 1;
  status = gGameStatus;
  if ((*((int *) (status + 0x24))) != 0)
  {
    if (((*((unsigned short *) (status + 0x2A))) & (*((unsigned short *) (ws + 0x3BC)))) != 0)
    {
      goto lab_inc;
    }
    goto lab_800;
  }
  if (((*((unsigned short *) (ws + 0x3BC))) & (*((unsigned short *) (((unsigned char *) gCameraState) + 0x14F4)))) == 0)
  {
    goto lab_800;
  }
  lab_inc:
  p = (int *) (status + 0x14F8);

  val = *p;
  __repair_phase_m = val + 1;
  *p = __repair_phase_m;
  if (__repair_phase_m > 0x3F)
  {
    p = (int *) (status + 0x14F4);
    m = val - 0x3F;
    do
    {
      if ((m + 1) > 0)
      {
        m = (m >> 6) + 1;
        *p = m;
      }
      else
      {
        __repair_phase_m = (val >> 6) + 1;
        *p = __repair_phase_m;
      }
    }
    while (0);
    if ((*p) > 8)
    {
      *p = 8;
    }
  }
  goto lab_84c;
  lab_800:
  if ((*((int *) (status + 0x14F8))) != 0)
  {
    startEffectTimer(work + 0x20, 0, (void *) 0x084EBFD8);
    {
      short idx = *((short *) (((unsigned char *) entity) + 0x22));
      *((unsigned char *) ((((unsigned char *) entity) + (idx * 2)) + 0x19)) = 0;
      do { do { invokeScriptStep(((unsigned char *) entity) + 0x18, ((unsigned char *) entity) + 0x22, *((void **) 0x08671BB0)); } while (0); } while (0);
    }
    goto lab_84a;
  }
  else
  {
    *((int *) (status + 0x14F4)) = 0;
    *((int *) (status + 0x14F8)) = 0;
  }

  lab_84a:
  ;

  ;
  ;
  lab_84c:
  setDirectionVector(state, state[0x10]);

  v = 0x60000;
  if (((*((unsigned short *) (ws + 0x14FC))) & 0x10) != 0)
  {
    v = 0x180000;
  }
  {
    int tx = (*((int *) (ws + 0x1728))) + v;
    int sx = *((int *) (state + 0x00));
    int dx = tx - sx;
    if (dx < 0)
    {
      dx += 0xF;
    }
    *((int *) (state + 0x00)) = sx + (dx >> 4);
    {
      int ty = (*((int *) (ws + 0x172C))) + (*((int *) (state + 0x0C)));
      int sy = *((int *) (state + 0x04));
      int dy = ty - sy;
      if (dy < 0)
      {
        dy += 0xF;
      }
      *((int *) (state + 0x04)) = sy + (dy >> 4);
    }
    if ((*((int *) (state + 0x00))) > (*((int *) (ws + 0x1728))))
    {
      *((unsigned short *) (((unsigned char *) sprite) + 2)) = (*((unsigned short *) (((unsigned char *) sprite) + 2))) | 0x10;
    }
    else
    {
      *((unsigned short *) (((unsigned char *) sprite) + 2)) = (*((unsigned short *) (((unsigned char *) sprite) + 2))) & 0xFFEF;
    }
    ((void (*)(void *, void *)) 0x08003D41)(sprite, ws);
    do
    {
      do { setSpriteScreenPosition(sprite, state); } while (0);
    }
    while (0);
    *((int *) (ws + 0x14FC)) = *((int *) state);
    *((int *) (ws + 0x15A0)) = *((int *) (state + 4));
  }
  if ((*((unsigned char *) (ws + 0x14ED))) != 0x8A)
  {
    spawnVariant2Effect(*((int *) state), *((int *) (state + 4)), 0);
  }
  {
    do { do { do { void (*fn)(void *) = *((void (**)(void *)) (((unsigned char *) entity) + 0x24));
    fn(entity); } while (0); } while (0); } while (0);
  }
  end:
  return;

}

