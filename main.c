#include "mongoose.h"

static void fn(struct mg_connection *c, int ev, void *ev_data) {
  if (ev == MG_EV_HTTP_MSG) {
    struct mg_http_message *hm = (struct mg_http_message *) ev_data;

    if (mg_match(hm->uri, mg_str("/api/dados"), NULL)) {
      mg_http_reply(c, 200, "Content-Type: application/json\r\n",
                    "{\"mensagem\": \"Dados vindos do C!\", \"tempo_ms\": %llu}\n",
                    mg_millis());
    } else {
      struct mg_http_serve_opts opts = {.root_dir = "web_root"};
      mg_http_serve_dir(c, hm, &opts);
    }
  }
}

int main(int argc, char *argv[]) {
  struct mg_mgr mgr;
  const char *porta = "80";  // Porta padrão caso nenhum argumento seja passado
  char url[64];

  // Se o usuário passou um argumento (ex: ./servidor 8080)
  if (argc > 1) {
    int p = atoi(argv[1]);
    if (p <= 0 || p > 65535) {
      printf("Porta invalida: %s. Use um numero entre 1 e 65535.\n", argv[1]);
      return 1;
    }
    porta = argv[1];
  }

  // Monta a URL completa usando localhost (ou substitua por 0.0.0.0)
  mg_snprintf(url, sizeof(url), "http://localhost:%s", porta);

  mg_mgr_init(&mgr);

  if (mg_http_listen(&mgr, url, fn, NULL) == NULL) {
    printf("Erro ao iniciar na porta %s (portas abaixo de 1024 exigem sudo no Linux).\n", porta);
    return 1;
  }

  printf("Servidor rodando em %s\n", url);
  for (;;) mg_mgr_poll(&mgr, 1000);

  mg_mgr_free(&mgr);
  return 0;
}
