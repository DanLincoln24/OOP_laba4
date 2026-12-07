#include "sphere.cpp"
#include "cone.cpp"
#include "cube.cpp"
#include "body_collection.cpp"

int main() {
    BodyCollection col;
    col.add(new Sphere(2.0));
    col.add(new Cube(3.0));
    col.add(new Cone(2.0, 4.0));

    for (size_t i = 0; i < col.size(); ++i) {
        std::cout << *col[i];
        std::cout << "surfaceArea = " << col[i]->surfaceArea() << '\n';
        if (auto* s = dynamic_cast<Sphere*>(col[i])) {
            std::cout << "specific radius = " << s->radius() << '\n';
        } else if (auto* c = dynamic_cast<Cube*>(col[i])) {
            std::cout << "specific edge = " << c->edge() << '\n';
        } else if (auto* n = dynamic_cast<Cone*>(col[i])) {
            std::cout << "specific slantHeight = " << n->slantHeight() << '\n';
        }
    }

    std::cout << "total metric = " << col.totalMetric() << '\n';
    return 0;
}