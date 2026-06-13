#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>

//Точка
struct Point {
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}
};

//Фокус
struct Focus {
    Point center;      //координаты фокуса
    double radius;     //радиус окружности
    Point touchPoint;  //точка касания
};

//Поворот точки на угол theta
Point rotatePoint(const Point& p, double theta, bool inverse = false) {
    double cosT = std::cos(theta), sinT = std::sin(theta);
    if (inverse == true) {
        //обратный поворот
        return Point(p.x * cosT - p.y * sinT, p.x * sinT + p.y * cosT);
    }
    //прямой поворот
    return Point(p.x * cosT + p.y * sinT, -p.x * sinT + p.y * cosT);
}

int main() {
    double a11, a12, a22, b1, b2, C;
    std::cin >> a11 >> a12 >> a22 >> b1 >> b2 >> C;

    //Тип кривой
    double D = a11 * a22 - a12 * a12 / 4;

    //Угол поворота для удаления члена xy
    double theta = 0;
    if (a12 != 0) {
        theta = 0.5 * std::atan2(a12, a11 - a22);
    }

    double cosT = std::cos(theta), sinT = std::sin(theta);

    //Коэффиценты после поворота
    double A11 = a11 * cosT * cosT + a12 * cosT * sinT + a22 * sinT * sinT;
    double A22 = a11 * sinT * sinT - a12 * cosT * sinT + a22 * cosT * cosT;
    double B1 = b1 * cosT + b2 * sinT;
    double B2 = -b1 * sinT + b2 * cosT;
    

    //Центр в начале координат
    double shiftX = -B1 / (2 * A11);
    double shiftY = -B2 / (2 * A22);
    double constTerm = C - B1 * B1 / (4 * A11) - B2 * B2 / (4 * A22);
    double right = -constTerm;

    //Вырожденный случай, а именно прямые или точка
    if (right == 0) {
        std::cout << "0" << std::endl;
        return 0;
    }

    //Окружность
    if (D > 0 && A11 == A22 && a12 == 0) {
        std::cout << "1" << std::endl;
        std::cout << "0 0" << std::endl;
        std::cout << "0" << std::endl;
        std::cout << "0 0" << std::endl;
        return 0;
    }

    std::vector<Focus> focusType;

    //Эллипс
    if (D > 0) {
        double a, b;
        if (right > 0) {
            a = std::sqrt(right / A11);
            b = std::sqrt(right / A22);
        }
        else {
            a = std::sqrt(-right / A11);
            b = std::sqrt(-right / A22);
        }

        //большая полуось
        if (a < b) {
            double temp = a;
            a = b;
            b = temp;
        }

        double e = std::sqrt(1 - b * b / (a * a));  //эксцентриситет
        double cFocus = a * e;                 //расстояние до фокуса
        double dirDist = a / e;                //расстояние до директрисы

        //Левый и правый фокус
        for (int sign : {-1, 1}) {
            Focus f;
            Point focusRotated(sign * cFocus, 0);
            double dirX = sign * dirDist;

            //Расстояние от фокуса до директрисы
            double dist = dirX - focusRotated.x;
            f.radius = (dist >= 0) ? dist : -dist;

            Point touchRotated(dirX, 0);  //точка касания

            //Возвращение в исходные координаты
            f.center = rotatePoint(focusRotated, theta, true);
            f.center.x += shiftX * cosT - shiftY * sinT;
            f.center.y += shiftX * sinT + shiftY * cosT;

            f.touchPoint = rotatePoint(touchRotated, theta, true);
            f.touchPoint.x += shiftX * cosT - shiftY * sinT;
            f.touchPoint.y += shiftX * sinT + shiftY * cosT;

            focusType.push_back(f);
        }
    }
    //Гипербола
    else if (D < 0) {
        double a, b;
        if (right > 0) {
            a = std::sqrt(right / ((A11 > 0) ? A11 : -A11));
            b = std::sqrt(right / ((A22 > 0) ? A22 : -A22));
        }
        else {
            a = std::sqrt(-right / ((A11 > 0) ? A11 : -A11));
            b = std::sqrt(-right / ((A22 > 0) ? A22 : -A22));
        }

        if (A11 < 0) {
            double temp = a;
            a = b;
            b = temp;
        }

        double e = std::sqrt(1 + b * b / (a * a));  //эксцентриситет
        double cFocus = a * e;
        double dirDist = a / e;

        for (int sign : {-1, 1}) {
            Focus f;
            Point focusRotated(sign * cFocus, 0);
            double dirX = sign * dirDist;

            double dist = dirX - focusRotated.x;
            f.radius = (dist >= 0) ? dist : -dist;

            Point touchRotated(dirX, 0);

            f.center = rotatePoint(focusRotated, theta, true);
            f.center.x += shiftX * cosT - shiftY * sinT;
            f.center.y += shiftX * sinT + shiftY * cosT;

            f.touchPoint = rotatePoint(touchRotated, theta, true);
            f.touchPoint.x += shiftX * cosT - shiftY * sinT;
            f.touchPoint.y += shiftX * sinT + shiftY * cosT;

            focusType.push_back(f);
        }
    }
    //Парабола
    else if (D == 0) {
        double p;

        //Парабола OX
        if (A11 != 0) {
            p = right / A11;
            double dirX = -p / 2;     //директриса
            double focusX = p / 2;    //фокус

            Focus f;
            Point focusRotated(focusX, 0);
            double dist = dirX - focusX;
            f.radius = (dist >= 0) ? dist : -dist;
            Point touchRotated(dirX, 0);

            f.center = rotatePoint(focusRotated, theta, true);
            f.center.x += shiftX * cosT - shiftY * sinT;
            f.center.y += shiftX * sinT + shiftY * cosT;

            f.touchPoint = rotatePoint(touchRotated, theta, true);
            f.touchPoint.x += shiftX * cosT - shiftY * sinT;
            f.touchPoint.y += shiftX * sinT + shiftY * cosT;

            focusType.push_back(f);
        }
        //Парабола OY
        else if (A22 != 0) {
            p = right / A22;
            double dirY = -p / 2;
            double focusY = p / 2;

            Focus f;
            Point focusRotated(0, focusY);
            double dist = dirY - focusY;
            f.radius = (dist >= 0) ? dist : -dist;
            Point touchRotated(0, dirY);

            f.center = rotatePoint(focusRotated, theta, true);
            f.center.x += shiftX * cosT - shiftY * sinT;
            f.center.y += shiftX * sinT + shiftY * cosT;

            f.touchPoint = rotatePoint(touchRotated, theta, true);
            f.touchPoint.x += shiftX * cosT - shiftY * sinT;
            f.touchPoint.y += shiftX * sinT + shiftY * cosT;

            focusType.push_back(f);
        }
    }

    //Вывод
    std::cout << focusType.size() << std::endl;
    std::cout << std::fixed << std::setprecision(6);
    for (const auto& f : focusType) {
        std::cout << f.center.x << " " << f.center.y << std::endl;
        std::cout << f.radius << std::endl;
        std::cout << f.touchPoint.x << " " << f.touchPoint.y << std::endl;
    }

    return 0;
}