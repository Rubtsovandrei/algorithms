#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

const int64_t kMAxInt = 1000000001;

class Point {
 private:
  int64_t x_;
  int64_t y_;

 public:
  Point() : x_(0), y_(0) {
  }

  Point(const int64_t& x, const int64_t& y) : x_(x), y_(y) {
  }

  int64_t GetX() const {
    return x_;
  }

  int64_t GetY() const {
    return y_;
  }

  std::string ToString() const {
    std::string str_x = std::to_string(x_);
    std::string str_y = std::to_string(y_);
    std::string str_point = "Point(" + str_x + ", " + str_y + ")";
    return str_point;
  }

  ~Point() = default;
};

bool operator<(Point a, Point b) {
  return a.GetX() < b.GetX() || (a.GetX() == b.GetX() && a.GetY() < b.GetY());
}

bool operator==(const Point& first_point, const Point& second_point) {
  return (first_point.GetX() == second_point.GetX()) && (first_point.GetY() == second_point.GetY());
}

class Vector {
 private:
  int64_t x_;
  int64_t y_;

 public:
  Vector() : x_(0), y_(0) {
  }

  Vector(const int64_t& x, const int64_t& y) : x_(x), y_(y) {
  }

  Vector(const Point& first_point, const Point& second_point)
      : x_(second_point.GetX() - first_point.GetX()), y_(second_point.GetY() - first_point.GetY()) {
  }

  int64_t GetX() const {
    return x_;
  }

  int64_t GetY() const {
    return y_;
  }

  int64_t LenSqr() const {
    return x_ * x_ + y_ * y_;
  }

  ~Vector() = default;
};

int64_t Scalar(const Vector& first_vec, const Vector& second_vec) {
  return (first_vec.GetX() * second_vec.GetX()) + (first_vec.GetY() * second_vec.GetY());
}

int64_t Cross(const Vector& first_vec, const Vector& second_vec) {
  return (first_vec.GetX() * second_vec.GetY()) - (first_vec.GetY() * second_vec.GetX());
}

int64_t Sign(int64_t surf) {
  if (surf < 0) {
    return -1;
  }
  if (surf > 0) {
    return 1;
  }
  return 0;
}

class Segment {
 private:
  Point a_;
  Point b_;

 public:
  Segment() : a_(Point()), b_(Point()) {
  }

  Segment(const Point& a, const Point& b) : a_(a), b_(b) {
  }

  Point GetA() const {
    return a_;
  }

  Point GetB() const {
    return b_;
  }

  bool ContainsPoint(const Point& point) const {
    Vector first_vec(point, a_);
    Vector second_vec(point, b_);
    return (Cross(first_vec, second_vec) == 0) && (Scalar(first_vec, second_vec) <= 0);
  }

  bool CrossesSegment(const Segment& segment) const {
    int64_t surface_first = Cross(Vector(a_, b_), Vector(a_, segment.GetA()));
    int64_t surface_second = Cross(Vector(a_, b_), Vector(a_, segment.GetB()));
    int64_t surface_third = Cross(Vector(segment.GetA(), segment.GetB()), Vector(segment.GetA(), a_));
    int64_t surface_fourth = Cross(Vector(segment.GetA(), segment.GetB()), Vector(segment.GetA(), b_));
    if (ContainsPoint(segment.GetA()) || ContainsPoint(segment.GetB()) || segment.ContainsPoint(a_) ||
        segment.ContainsPoint(b_)) {
      return true;
    }
    if (surface_first == 0 && surface_second == 0 && surface_fourth == 0 && surface_third == 0) {
      return Scalar(Vector(a_, segment.GetA()), Vector(a_, segment.GetB())) <= 0 ||
             Scalar(Vector(segment.GetA(), a_), Vector(segment.GetA(), b_)) <= 0 ||
             Scalar(Vector(b_, segment.GetA()), Vector(b_, segment.GetA())) <= 0 ||
             Scalar(Vector(segment.GetB(), a_), Vector(segment.GetB(), b_)) <= 0;
    }
    surface_first = Sign(surface_first);
    surface_second = Sign(surface_second);
    surface_third = Sign(surface_third);
    surface_fourth = Sign(surface_fourth);
    return (surface_first * surface_second <= 0 && surface_third * surface_fourth <= 0);
  }
};

struct Pointstat {
  Point point;
  bool is_up;

  Pointstat(const Point& p, bool is_up) : point(p), is_up(is_up) {
  }
};

bool operator<(Pointstat a, Pointstat b) {
  return a.point.GetX() < b.point.GetX() || (a.point.GetX() == b.point.GetX() && a.point.GetY() < b.point.GetY());
}

bool operator==(const Pointstat& first_point, const Pointstat& second_point) {
  return (first_point.point.GetX() == second_point.point.GetX()) &&
         (first_point.point.GetY() == second_point.point.GetY());
}

bool ContainsPoint(const std::vector<Segment>& shell, const Point& point) {
  Segment longy(point, Point(kMAxInt, point.GetY() + 1));
  int64_t counter = 0;
  for (size_t i = 0; i < shell.size(); ++i) {
    if (longy.CrossesSegment(shell[i])) {
      ++counter;
    }
    if (shell[i].ContainsPoint(point)) {
      return true;
    }
  }
  return counter % 2 == 1;
}

bool OnSurface(const std::vector<Segment>& shell, const Point& point) {
  for (size_t i = 0; i < shell.size(); ++i) {
    if (shell[i].ContainsPoint(point)) {
      return true;
    }
  }
  return false;
}

std::vector<Segment> Edges(const std::vector<Point>& points) {
  size_t size = points.size();
  std::vector<Segment> edges(size);
  for (size_t i = 0; i < size; ++i) {
    if (i == size - 1) {
      edges[i] = Segment(points[i], points[0]);
    } else {
      edges[i] = Segment(points[i], points[i + 1]);
    }
  }
  return edges;
}

int State(const std::vector<Segment> edges, const Pointstat& point, int64_t d) {
  Point check;
  if (point.is_up) {
    check = Point(point.point.GetX(), point.point.GetY() - d);
  } else {
    check = Point(point.point.GetX(), point.point.GetY() + d);
  }
  if (OnSurface(edges, check)) {
    return 0;
  }
  if (ContainsPoint(edges, check)) {
    return 1;
  }
  return -1;
}

bool IsFineSide(const std::vector<Segment>& edges, int64_t x) {
  std::vector<Segment> fun;
  for (size_t i = 0; i < edges.size(); ++i) {
    if (edges[i].GetA().GetX() == x && edges[i].GetB().GetX() == x) {
      fun.push_back(edges[i]);
    }
  }
  for (size_t i = 0; i < fun.size(); ++i) {
    for (size_t j = i; j < fun.size(); ++j) {
      if ((fun[i].ContainsPoint(fun[j].GetB()) && !(fun[j].GetB() == fun[i].GetA()) &&
           !(fun[j].GetB() == fun[i].GetB())) ||
          (fun[i].ContainsPoint(fun[j].GetA()) && !(fun[j].GetA() == fun[i].GetA()) &&
           !(fun[j].GetA() == fun[i].GetB())) ||
          (fun[j].ContainsPoint(fun[i].GetB()) && !(fun[i].GetB() == fun[j].GetA()) &&
           !(fun[i].GetB() == fun[j].GetB())) ||
          (fun[j].ContainsPoint(fun[i].GetA()) && !(fun[i].GetA() == fun[j].GetA()) &&
           !(fun[i].GetA() == fun[j].GetB()))) {
        return false;
      }
    }
  }
  return true;
}

int64_t Diametrisation(const std::vector<Segment>& edges, const std::vector<Pointstat>& stat_points, int64_t d) {
  int64_t counter = 0;
  int64_t min_x = stat_points[0].point.GetX();
  int64_t max_x = stat_points[stat_points.size() - 1].point.GetX();
  int64_t cur_x = min_x;
  std::vector<int64_t> y_for_min_x;
  size_t i = 0;
  while (cur_x == min_x) {
    y_for_min_x.push_back(stat_points[i].point.GetY());
    ++i;
    cur_x = stat_points[i].point.GetX();
  }
  int prev_state = 0;
  int64_t prev_x = min_x;
  if (y_for_min_x.back() - y_for_min_x.front() > d) {
    return -1;
  }
  if (y_for_min_x.back() - y_for_min_x.front() == d) {
    ++counter;
    if (IsFineSide(edges, min_x)) {
      prev_state = 0;
    } else {
      prev_state = -1;
    }
  } else {
    prev_state = -1;
  }
  while (cur_x != max_x) {
    int cur_state = State(edges, stat_points[i], d);
    if (prev_x == cur_x) {
      prev_x = cur_x;
      prev_state = cur_state;
      ++i;
      cur_x = stat_points[i].point.GetX();
      continue;
    }
    if (cur_state == 0 && prev_state == 0) {
      return -1;
    }
    if (cur_state * prev_state < 0) {
      ++counter;
    }
    if (cur_state == 0) {
      ++counter;
    }
    prev_state = cur_state;
    prev_x = cur_x;
    ++i;
    cur_x = stat_points[i].point.GetX();
  }
  std::vector<int64_t> y_for_max_x;
  Point max_point;
  while (i < stat_points.size()) {
    y_for_max_x.push_back(stat_points[i].point.GetY());
    max_point = stat_points[i].point;
    ++i;
  }
  if (y_for_max_x.back() - y_for_max_x.front() > d) {
    return -1;
  }
  if (y_for_max_x.back() - y_for_max_x.front() == d) {
    if (prev_state == 0 && IsFineSide(edges, max_x)) {
      return -1;
    }
    ++counter;
  } else if (prev_state > 0) {
    ++counter;
  }
  return counter;
}

int main() {
  int64_t n = 0;
  int64_t d = 0;
  std::cin >> n >> d;
  int64_t x = 0;
  int64_t y = 0;
  std::vector<Point> points(n);
  for (int64_t i = 0; i < n; ++i) {
    std::cin >> x >> y;
    points[i] = Point(x, y);
  }
  std::vector<Pointstat> stat_points;
  Point minpoint = *std::min_element(points.begin(), points.end());
  Point maxpoint = *std::max_element(points.begin(), points.end());
  size_t idx_min = std::distance(points.begin(), std::find(points.begin(), points.end(), minpoint));
  size_t idx_max = std::distance(points.begin(), std::find(points.begin(), points.end(), maxpoint));
  size_t idx_move = idx_min;
  while (idx_move != idx_max) {
    stat_points.emplace_back(points[idx_move], false);
    idx_move = (idx_move + 1) % points.size();
  }
  while (idx_move != idx_min) {
    stat_points.emplace_back(points[idx_move], true);
    idx_move = (idx_move + 1) % points.size();
  }
  std::sort(stat_points.begin(), stat_points.end());
  std::vector<Segment> edges = Edges(points);
  int64_t answer = Diametrisation(edges, stat_points, d);
  if (answer == -1) {
    std::cout << "Infinity" << '\n';
  } else {
    std::cout << answer << '\n';
  }
  return 0;
}