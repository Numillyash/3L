
/* File for 'narrow_bridge' task implementation.
   SPbSTU, IBKS, 2017 */

#include <stdio.h>
#include "tests/threads/tests.h"
#include "threads/thread.h"
#include "threads/synch.h"
#include "narrow-bridge.h"

int on_bridge;													   // текущее количество на мосту
int on_dir;														   // текущее направление моста
int is_first;													   // сколько осталось машин для нормального начала алгоритма
int car_left, car_right, doc_left, doc_right;					   // количества машинок и скорых
struct semaphore s_car_left, s_doc_left, s_car_right, s_doc_right; // семафоры для машинок

/*
enum car_priority
{
   car_normal = 0,   // Low priority car
   car_emergency = 1 // High priority car
};

enum car_direction
{
   dir_left = 0, // Going from left -> right
   dir_right = 1 // Going from right -> left
};
*/

// Called before test. Can initialize some synchronization objects.
void narrow_bridge_init(void)
{
	// инициализируем семафоры нулем
	sema_init(&s_car_left, 0);
	sema_init(&s_doc_left, 0);
	sema_init(&s_car_right, 0);
	sema_init(&s_doc_right, 0);

	// обнуляем количества
	car_left = 0;
	car_right = 0;
	doc_left = 0;
	doc_right = 0;

	// задаем состояние моста
	on_bridge = 0;
	on_dir = 0;
	is_first = 2;
}

void arrive_bridge(enum car_priority prio, enum car_direction dir)
{

	/*
	3-х значное число, отвечающее за машину
	1-й знак - первая ли машина
	2-й знак - повышен ли приоритет
	3-й знак - направление
	*/
	int i = 4 * is_first + prio * 2 + dir;
startSwitch:
	switch (i)
	{
	case 0:
		// обычная слева направо
		car_left++;
		sema_down(&s_car_left);
		break;
	case 1:
		// обычная справа налево
		car_right++;
		sema_down(&s_car_right);
		break;
	case 2:
		// скорая слева направо
		doc_left++;
		sema_down(&s_doc_left);
		break;
	case 3:
		// скорая справа налево
		doc_right++;
		sema_down(&s_doc_right);
		break;
	case 4:
		// обычная слева направо, вторая
	case 5:
		// обычная справа налево, вторая
	case 6:
		// скорая слева направо, вторая
	case 7:
		// скорая справа налево, вторая
		if (on_dir == dir)
		{
			is_first = 0;
			on_bridge = 2;
		}
		else
		{
			i -= 4;
			goto startSwitch;
		}
		break;
	case 8:
		// обычная слева направо, первая
	case 9:
		// обычная справа налево, первая
	case 10:
		// скорая слева направо, первая
	case 11:
		// скорая справа налево, первая
		is_first = 1;
		on_bridge = 1;
		on_dir = dir;
		break;

	default:
		break;
	}
}

void exit_bridge(enum car_priority prio UNUSED, enum car_direction dir UNUSED)
{
	on_bridge--; // количество стало на 1 меньше

	// запускаем новые 2 только когда уехали старые 2
	if (!on_bridge)
	{
		{
			// много скорых
			if (doc_left > doc_right) // если скорых слева больше чем справа
			// логика - пускаем те, где больше
			{
				if (doc_left > 1) // если слева хотя бы 2 скорые
				{
					// пускаем две скорые
					doc_left--;
					doc_left--;
					sema_up(&s_doc_left);
					sema_up(&s_doc_left);
					on_bridge++;
					on_bridge++;
					return;
				}
			}
			else // справа скорых больше чем слева
			{
				if (doc_right > 1) // тоже самое, но в другом порядке
				{
					doc_right--;
					doc_right--;
					sema_up(&s_doc_right);
					sema_up(&s_doc_right);
					on_bridge++;
					on_bridge++;
					return;
				}
			}

			// не более 1 скорой
			if (doc_left > doc_right) // если слева больше чем справа
			{
				if (doc_left == 1) // если слева ровно одна скорая
				{
					// пускаем одну скорую
					doc_left--;
					sema_up(&s_doc_left);
					on_bridge++;
					// если слева есть машинки, пускаем 1 вместе со скорой
					if (car_left > 0)
					{
						car_left--;
						sema_up(&s_car_left);
						on_bridge++;
					}
					return;
				}
			}
			else // тоже самое но справа
			{
				if (doc_right == 1)
				{
					doc_right--;
					sema_up(&s_doc_right);
					on_bridge++;
					if (car_right > 0)
					{
						car_right--;
						sema_up(&s_car_right);
						on_bridge++;
					}
					return;
				}
			}
			// скорых больше нет (они приняли ислам)
			// осталось много машин // тоже самое что и со скорыми
			if (car_left > car_right)
			{
				if (car_left > 1)
				{
					car_left--;
					car_left--;
					sema_up(&s_car_left);
					sema_up(&s_car_left);
					on_bridge++;
					on_bridge++;
					return;
				}
			}
			else
			{
				if (car_right > 1)
				{
					car_right--;
					car_right--;
					sema_up(&s_car_right);
					sema_up(&s_car_right);
					on_bridge++;
					on_bridge++;
					return;
				}
			}

			// осталось не более 1 машины

			if (car_left > car_right)
			{
				if (car_left > 1)
				{
					car_left--;
					car_left--;
					sema_up(&s_car_left);
					sema_up(&s_car_left);
					on_bridge++;
					on_bridge++;
					return;
				}
			}
			else
			{
				if (car_left == 1)
				{
					car_left--;
					sema_up(&s_car_left);
					on_bridge++;
					return;
				}
			}
		}
	}
}
