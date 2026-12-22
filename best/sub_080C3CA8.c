inline static u32 inline_fn(u32 *arg0)
{
  return *arg0;
}

void sub_080C3CA8(void)
{
  u32 v1;
  u32 v2;
  v1 = inline_fn((u32 *) 0x030026BC);
  v2 = 0;
  if (v2 < v1)
  {
    u32 two;
    two = 2;
    do
    {
      u32 *arrp;
      u32 *base;
      u32 *last;
      u32 first;
      u32 mask;
      u32 child;
      u32 *node;
      u32 *parp;
      u32 *chat;
      u32 childval;
      arrp = (u32 *) 0x03002700;
      base = (u32 *) inline_fn((u32 *) 0x03002700);
      first = inline_fn(base + 1);
      ;
      *(base + 1) = inline_fn((u32 *) (((u32) base) + v1 * 4));
      *((u32 *) (((u32) base) + (v1 << 2))) = first;
      v1 -= 1;
      v2 += 1;
      do
      {
        do
        {
          if (two <= v1)
          {
            two = 1;
            mask = 0xFFFFF;
            while (1)
            {
              child = two << 1;
              do
              {
                if (child < v1)
                {
                  node = (u32 *) (((u32) inline_fn((u32 *) 0x03002700)) + (two << 3));
                  if ((inline_fn(node) & mask) > (inline_fn(node + 1) & mask))
                  {
                    do { do { child += 1; } while (0); } while (0);
                  }
                }
              }
              while (0);
              do { do { do { do { do { do { do { do { chat = (u32 *) (((u32) inline_fn((u32 *) 0x03002700)) + (child << 2)); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
              {
                childval = inline_fn(chat);
              }
              do { parp = (u32 *) (((u32) inline_fn((u32 *) 0x03002700)) + (two << 2)); } while (0);
              if ((inline_fn(parp) & mask) <= (childval & mask))
              {
                break;
              }
              *chat = inline_fn(parp);
              *parp = childval;
              if ((child << 1) > v1)
              {
                break;
              }
              do { two = child; } while (0);
            }

          }
        }
        while (0);
      }
      while (0);
    }
    while (v2 < inline_fn((u32 *) 0x030026BC));
  }
}

