/* PipeWire-Soundausgabe für XDigger.
 * Wird per #include "sound_pipewire.inc" in sound.c eingebunden,
 * und zwar NACH Fill_TonBuffer() und VOR Check_DSP().
 *
 * Die Includes (#include <pipewire/pipewire.h>, <spa/utils/ringbuffer.h>
 * usw.) stehen in sound.c – hier werden nur die Implementierungen
 * definiert.
 */
#ifdef SOUND_PIPEWIRE

#define PW_RING_SIZE 4096   /* muss Zweierpotenz sein */

static struct pw_main_loop *pw_loop    = NULL;
static struct pw_stream    *pw_stream  = NULL;
static struct spa_ringbuffer pw_ring;
static uint8_t   pw_ring_data[PW_RING_SIZE];
static pthread_t pw_thread;
static Bool      pw_thread_started = False;

/* Echtzeit-Callback: liest aus dem Ringpuffer, fuellt mit Stille auf. */
static void on_pw_process(void *userdata)
{
  struct pw_buffer *b;
  struct spa_buffer *buf;
  uint8_t *dst;
  uint32_t index, avail, size, to_write;
  int maxsize;
  (void)userdata;

  if ((b = pw_stream_dequeue_buffer(pw_stream)) == NULL) return;
  buf = b->buffer;
  if ((dst = buf->datas[0].data) == NULL) {
    pw_stream_queue_buffer(pw_stream, b);
    return;
  }

  maxsize = buf->datas[0].maxsize;
  if (b->requested)
    size = SPA_MIN((uint32_t)b->requested, (uint32_t)maxsize);
  else
    size = maxsize;

  spa_ringbuffer_get_read_index(&pw_ring, &index);
  avail    = pw_ring.writeindex - index;
  to_write = SPA_MIN(avail, size);

  if (to_write > 0) {
    spa_ringbuffer_read_data(&pw_ring, pw_ring_data, PW_RING_SIZE,
                             index & (PW_RING_SIZE - 1),
                             dst, to_write);
    spa_ringbuffer_read_update(&pw_ring, index + to_write);
  }
  if (to_write < size)
    memset(dst + to_write, 0x80, size - to_write);

  buf->datas[0].chunk->offset = 0;
  buf->datas[0].chunk->stride = 1;
  buf->datas[0].chunk->size   = size;
  pw_stream_queue_buffer(pw_stream, b);
}

static const struct pw_stream_events pw_stream_events = {
  PW_VERSION_STREAM_EVENTS,
  .process = on_pw_process,
};

static void *pw_main_loop_thread(void *arg)
{
  pw_main_loop_run((struct pw_main_loop *)arg);
  return NULL;
}

Bool Check_PipeWire(Bool msg)
{
  /* Wird der Check aus dem SD_AUTO-Pfad aufgerufen, aber ein anderer
   * Sounddienst ist bereits aktiv? Dann nicht ueberschreiben. */
  if (sound_device != SD_AUTO && sound_device != SD_PIPEWIRE) return False;

  const struct spa_pod *params[1];
  uint8_t pod_buffer[1024];
  struct spa_pod_builder b = SPA_POD_BUILDER_INIT(pod_buffer, sizeof(pod_buffer));
  struct pw_properties *props;

  if (pw_stream != NULL) return True;
  pw_init(NULL, NULL);

  pw_loop = pw_main_loop_new(NULL);
  if (!pw_loop) {
    if (msg || debug)
      fprintf(stderr, "%s: couldn't create PipeWire main loop\n", progname);
    return False;
  }
  spa_ringbuffer_init(&pw_ring);

  props = pw_properties_new(
    PW_KEY_MEDIA_TYPE,     "Audio",
    PW_KEY_MEDIA_CATEGORY, "Playback",
    PW_KEY_MEDIA_ROLE,     "Game",
    NULL);
  pw_properties_set(props, PW_KEY_NODE_LATENCY, "256/44100");

  pw_stream = pw_stream_new_simple(
    pw_main_loop_get_loop(pw_loop),
    "xdigger-sound", props, &pw_stream_events, NULL);
  if (!pw_stream) {
    if (msg || debug)
      fprintf(stderr, "%s: couldn't create PipeWire stream\n", progname);
    pw_main_loop_destroy(pw_loop); pw_loop = NULL;
    return False;
  }

  params[0] = spa_format_audio_raw_build(&b, SPA_PARAM_EnumFormat,
    &SPA_AUDIO_INFO_RAW_INIT(
      .format   = SPA_AUDIO_FORMAT_U8,
      .channels = 1,
      .rate     = TON_DSP_RATE));

  if (pw_stream_connect(pw_stream, PW_DIRECTION_OUTPUT, PW_ID_ANY,
                        PW_STREAM_FLAG_AUTOCONNECT |
                        PW_STREAM_FLAG_MAP_BUFFERS |
                        PW_STREAM_FLAG_RT_PROCESS,
                        params, 1) < 0) {
    if (msg || debug)
      fprintf(stderr, "%s: couldn't connect PipeWire stream\n", progname);
    pw_stream_destroy(pw_stream); pw_stream = NULL;
    pw_main_loop_destroy(pw_loop); pw_loop = NULL;
    return False;
  }

  if (pthread_create(&pw_thread, NULL, pw_main_loop_thread, pw_loop) != 0) {
    if (msg || debug)
      fprintf(stderr, "%s: couldn't start PipeWire thread\n", progname);
    pw_stream_destroy(pw_stream); pw_stream = NULL;
    pw_main_loop_destroy(pw_loop); pw_loop = NULL;
    return False;
  }
  pw_thread_started = True;

  Fill_TonBuffer(TON_DSP_LOW, TON_DSP_HIGH, TON_DSP_RATE, False);
  sound_device = SD_PIPEWIRE;
  if (debug) fprintf(stderr, "%s: sound is PipeWire\n", progname);
  return True;
}

void Play_PipeWire_Sound(char ton_typ)
{
  uint32_t index, len, avail;
  if (pw_stream == NULL) return;
  if (ton_typ < 0 || ton_typ > 2) return;
  len = ton_laenge[(int)ton_typ];
  if (len == 0) return;
  if (len > PW_RING_SIZE / 2) len = PW_RING_SIZE / 2;

  spa_ringbuffer_get_write_index(&pw_ring, &index);
  avail = PW_RING_SIZE - (index - pw_ring.readindex);
  if (avail < len) return;

  spa_ringbuffer_write_data(&pw_ring, pw_ring_data, PW_RING_SIZE,
                            index & (PW_RING_SIZE - 1),
                            ton_buffer[(int)ton_typ], len);
  spa_ringbuffer_write_update(&pw_ring, index + len);
}

#endif /* SOUND_PIPEWIRE */
