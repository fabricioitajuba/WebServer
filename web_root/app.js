document.getElementById("btnBuscar").addEventListener("click", async () => {
  const visor = document.getElementById("resultado");
  visor.textContent = "Carregando...";

  try {
    const resposta = await fetch("/api/dados");
    const dados = await resposta.json();
    visor.textContent = JSON.stringify(dados, null, 2);
  } catch (erro) {
    visor.textContent = "Erro ao conectar: " + erro;
  }
});
