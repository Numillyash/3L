/*
  File for 'bear' task implementation.
*/

#include <stdio.h>
#include "tests/threads/tests.h"
#include "threads/malloc.h"
#include "threads/thread.h"
#include "threads/synch.h"
#include "devices/timer.h"

/*
Есть N пчел и 1 медведь. Они пользуются одним горшком меда, вмещающим К порций меда.
Сначала горшок пустой. Пока горшок не наполнится, медведь спит. Потом съедает весь мед, и снова
засыпает.  Каждая  пчела  многократно  собирает  одну  порцию  меда  и  кладет  ее  в  горшок.  Пчела,
которая приносит последнюю порцию меда и заполняет горшок, будит медведя. Представьте медведя
и пчел процессами, разработайте код, моделирующий их действия. Для синхронизации используйте
механизм, указанный в варианте. Во время поедания меда медведем пчелы могут собирать мед, но не
могут  складывать  его  в  горшок.  Во  время  сбора  меда  процесс  пчелы  вызывает  timer_sleep  на некоторое количество тиков (например, 10).
Тестирование решения:
pintos --qemu --  -q run "bear 20 17"
где первое число — количество пчел (N), второе число — вместительность горшка (K).
*/

typedef struct pot
{
    int pot_size;
    int pot_fill;
} POT;

POT pot;
struct semaphore bear_sema, bee_sema;
int waiting_bees;

static void init(unsigned int pot_size)
{
    pot.pot_size = pot_size;
    pot.pot_fill = 0;
    sema_init(&bear_sema, 0);
    sema_init(&bee_sema, 0);
    waiting_bees = 0;
}

static void bear(void *arg UNUSED)
{
    msg("Ognev created.\n");
    printf("Ognev is going to sleep. Wake up ASAP\n");
    sema_down(&bear_sema);

    while (1)
    {
        printf("Ognev is checking the laba. DO NOT DISTURB Ognev\n");
        timer_sleep(10);
        pot.pot_fill = 0;
        printf("Ognev had fucked all students\n");
        while (waiting_bees != 0)
        {
            sema_up(&bee_sema);
            waiting_bees--;
        }
        printf("Ognev is going to sleep. Wake up ASAP\n");
        sema_down(&bear_sema);
        //
    }
    // Not implemented.
}

static void bee(void *arg UNUSED)
{
    msg("Student %d created.\n", (int)arg);

    while (1)
    {
        timer_sleep(5); // полетели за медом
        timer_sleep(5); // летим обратно
        printf("Student %d want to hand in laba.\n", (int)arg);
        while (pot.pot_fill == pot.pot_size)
        {
            waiting_bees++;
            printf("Student %d waits\n", (int)arg);
            sema_down(&bee_sema);
            printf("Student %d got his turn, fuck this slow Ognev\n", (int)arg);
        }

        pot.pot_fill++;
        printf("Student %d had got a try. \nNow he is going to make new additional work. \nOgnev have to cancel %d more students of %d max auditory capacity\n", (int)arg, pot.pot_fill, pot.pot_size);
        if (pot.pot_fill == pot.pot_size)
        {
            printf("Student %d is waking up Ognev\n", (int)arg);
            sema_up(&bear_sema);
        }
    }
}

void test_bear(unsigned int num_bees, unsigned int pot_size)
{
    unsigned int i;
    init(pot_size);

    thread_create("ognev", PRI_DEFAULT, &bear, NULL);

    for (i = 0; i < num_bees; i++)
    {
        char name[32];
        snprintf(name, sizeof(name), "student_%d", i + 1);
        thread_create(name, PRI_DEFAULT, &bee, (void *)(i + 1));
    }

    timer_msleep(5000);
    pass();
}
