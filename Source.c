#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

struct BusRoute {
    int route_number;
    int start_stop;
    int end_stop;
    double length_km;
    int stops_count;
};

void input_route(struct BusRoute* route);
double calc_avg_distance(struct BusRoute route);
void check_and_print_route(struct BusRoute route, double max_avg);

int main(void) {
	setlocale(LC_ALL, "Russian");
    struct BusRoute r1, r2, r3;
    double max_avg;

    printf("Введите данные для маршрута 1:\n");
    input_route(&r1);

    printf("\nВведите данные для маршрута 2:\n");
    input_route(&r2);

    printf("\nВведите данные для маршрута 3:\n");
    input_route(&r3);

    printf("\nВведите пороговое среднее расстояние между остановками (км): ");
    scanf("%lf", &max_avg);

    printf("\nСреднее расстояние между остановками:\n");
    printf("Маршрут %d: %.2f км\n", r1.route_number, calc_avg_distance(r1));
    printf("Маршрут %d: %.2f км\n", r2.route_number, calc_avg_distance(r2));
    printf("Маршрут %d: %.2f км\n", r3.route_number, calc_avg_distance(r3));

    printf("\nМаршруты, где среднее расстояние меньше %.2f км:\n", max_avg);
    check_and_print_route(r1, max_avg);
    check_and_print_route(r2, max_avg);
    check_and_print_route(r3, max_avg);

    return 0;
}

void input_route(struct BusRoute* route) {
    printf("Номер маршрута: ");
    scanf("%d", &route->route_number);

    printf("Код начальной остановки: ");
    scanf("%d", &route->start_stop);

    printf("Код конечной остановки: ");
    scanf("%d", &route->end_stop);

    printf("Длина маршрута (км): ");
    scanf("%lf", &route->length_km);

    printf("Количество остановок: ");
    scanf("%d", &route->stops_count);
}

double calc_avg_distance(struct BusRoute route) {
    if (route.stops_count > 1) {
        return route.length_km / (route.stops_count - 1);
    }
    if (route.stops_count == 1) {
        return route.length_km;
    }
    return 0.0;
}

void check_and_print_route(struct BusRoute route, double max_avg) {
    double avg = calc_avg_distance(route);

    if (route.stops_count > 0 && avg < max_avg) {
        printf("Маршрут №%d (начало: %d, конец: %d, длина: %.2f км, остановок: %d, среднее между остановками: %.2f км)\n",
            route.route_number,
            route.start_stop,
            route.end_stop,
            route.length_km,
            route.stops_count,
            avg);
    }
}
