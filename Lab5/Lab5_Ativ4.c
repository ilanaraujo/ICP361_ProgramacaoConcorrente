/*
Autor: Ilan Araujo
Data: 03/05/2026
Descrição: Entrega do Laboratório 5, atividade 4, da disciplina Computação Concorrente
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

/* Variaveis globais */
int x = 0;
pthread_mutex_t x_mutex;
pthread_cond_t x_cond;

// Indica que já tem uma thread esperando os dois HELLO
int hello_wating = 0;

// Utilizadas na segunda thread B
pthread_mutex_t x_mutex2;
pthread_cond_t x_cond2;

/* Thread A (Imprime Hello) */
void *A (void *t) {
  printf("HELLO\n");

  pthread_mutex_lock(&x_mutex);
  x++; //incrementa contador de hellos
  if(x==2) { //se for o segundo hello, acorda quem espera
      pthread_cond_signal(&x_cond);
      pthread_cond_signal(&x_cond2);
  }
  pthread_mutex_unlock(&x_mutex);
  pthread_mutex_unlock(&x_mutex2);

  pthread_exit(NULL);
}

/* Thread B (Espera 2 Hellos para imprimir Bye) */
void *B (void *t) {
  if(!hello_wating){
    // Se não existir uma thread B aguardando os dois HELLO ainda
    hello_wating++; // Indica que já tem uma thread esperando
    pthread_mutex_lock(&x_mutex);
    while (x < 2) {
        pthread_cond_wait(&x_cond, &x_mutex);
    }
    pthread_mutex_unlock(&x_mutex);

    printf("BYEBYE\n");

    pthread_exit(NULL);
  } else {
    // Se já tiver uma thread B aguardando os dois HELLO
    pthread_mutex_lock(&x_mutex2);
    while (x < 2) {
        pthread_cond_wait(&x_cond2, &x_mutex2);
    }
    pthread_mutex_unlock(&x_mutex2);

    printf("BYEBYE\n");

    pthread_exit(NULL);
  }
}

int main(int argc, char *argv[]) {
  pthread_t threads[4]; // Altera para 4 o tamanho

  pthread_mutex_init(&x_mutex, NULL);
  pthread_cond_init(&x_cond, NULL);

  pthread_mutex_init(&x_mutex2, NULL);
  pthread_cond_init(&x_cond2, NULL);

  /* Criar 2 threads A e 1 thread B */
  pthread_create(&threads[0], NULL, A, NULL);
  pthread_create(&threads[1], NULL, A, NULL);
  pthread_create(&threads[2], NULL, B, NULL);
  pthread_create(&threads[3], NULL, B, NULL); // Segunda thread que imprime "HELLO"

  for (int i = 0; i < 4; i++) {
    pthread_join(threads[i], NULL);
  }

  pthread_mutex_destroy(&x_mutex);
  pthread_cond_destroy(&x_cond);
  return 0;
}