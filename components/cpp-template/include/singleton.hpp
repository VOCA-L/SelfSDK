/**
 * @brief CRTP 기반의 스레드 안전(Thread-safe)한 싱글톤 템플릿 클래스
 * @details 
 * 이 클래스를 상속받아 손쉽게 싱글톤 객체를 구현할 수 있습니다.
 * C++11 이상의 지역 정적 변수(Local static variable)를 사용하여 
 * 별도의 동기화 객체(Mutex) 없이도 완벽한 멀티스레드 안전성을 보장합니다.
 * @note [사용 방법]
 * 상속받는 자식 클래스는 반드시 생성자를 private으로 선언하고,
 * 이 부모 템플릿 클래스를 friend로 등록해야 합니다.
 * @code
 * class MyManager : public Singleton<MyManager> {
 * friend class Singleton<MyManager>; // 필수!
 * private:
 * MyManager() = default;             // 필수!
 * public:
 * void doSomething();
 * };
 * * // 사용: MyManager::getInstance().doSomething();
 * @endcode
 * @tparam T 싱글톤으로 만들고자 하는 대상 (자식) 클래스의 타입
 */
template <typename T>
class Singleton {
protected:
    Singleton() = default;
    ~Singleton() = default;

public:
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
    Singleton(Singleton&&) = delete;
    Singleton& operator=(Singleton&&) = delete;

    static T& getInstance() {
        static T instance;
        return instance;
    }
};