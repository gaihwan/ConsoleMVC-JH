# Console MVC PoC

Visual Studio 환경에서 C++ MVC 패턴을 검증하는 Proof of Concept 프로젝트입니다.  
빌드 모드에 따라 **Debug → gmock/gtest 자동 테스트**, **Release → 인터랙티브 콘솔 UI**로 동작이 전환됩니다.

---

## 프로젝트 구조

```
ConsoleMVC-JH/
├── ConsoleMVC-JH.sln
└── ConsoleMVC-JH/
    ├── IView.h               # View 추상 인터페이스 (gmock 목킹 대상)
    ├── CounterModel.h        # Model — 카운터 데이터 (increment / decrement / reset)
    ├── ConsoleView.h/.cpp    # View  — 콘솔 출력 구체 구현
    ├── CounterController.h/.cpp  # Controller — 명령 처리 + View 갱신
    ├── main.cpp              # #ifdef _DEBUG: 테스트 / #else: 인터랙티브 UI
    └── packages.config       # NuGet gmock 1.11.0
```

---

## MVC 구조

```
┌─────────────┐   handleXxx()   ┌──────────────────┐
│             │ ──────────────> │                  │
│ Controller  │                 │  CounterModel    │
│             │ <── getValue() ─│  (increment /    │
└─────────────┘                 │   decrement /    │
       │                        │   reset)         │
       │ render(value)          └──────────────────┘
       ▼
┌─────────────┐
│    IView    │  <── MockView (테스트)
│  (interface)│  <── ConsoleView (실제)
└─────────────┘
```

- **Model** : 순수 데이터. UI/프레임워크 의존성 없음
- **View** : `IView` 인터페이스로 추상화 → gmock으로 교체 가능
- **Controller** : Model 조작 후 `view->render()` 호출

---

## 환경 요구사항

| 항목 | 내용 |
|------|------|
| IDE | Visual Studio 2022 (v143 toolset) |
| 플랫폼 | Windows 10/11 x64 |
| 패키지 | gmock 1.11.0 (NuGet, `packages/` 디렉터리 포함) |
| C++ 표준 | C++14 이상 |

---

## 빌드 방법

### Visual Studio IDE

1. `ConsoleMVC-JH.sln` 열기
2. 상단 툴바에서 구성 선택 → **Debug** 또는 **Release**
3. `Ctrl + Shift + B` (빌드)

### MSBuild (CLI)

```powershell
# Debug 빌드
MSBuild ConsoleMVC-JH.sln -p:Configuration=Debug -p:Platform=x64

# Release 빌드
MSBuild ConsoleMVC-JH.sln -p:Configuration=Release -p:Platform=x64
```

출력 위치:
- Debug   → `x64\Debug\ConsoleMVC-JH.exe`
- Release → `x64\Release\ConsoleMVC-JH.exe`

---

## 모드별 동작

### Debug 모드 — gmock/gtest 자동 테스트

`#ifdef _DEBUG` 블록이 활성화됩니다. 실행하면 8개의 단위 테스트가 자동으로 수행됩니다.

```
[==========] Running 8 tests from 2 test suites.
[----------] 4 tests from CounterModelTest
[ RUN      ] CounterModelTest.InitialValueIsZero          [ OK ]
[ RUN      ] CounterModelTest.IncrementIncreasesValue     [ OK ]
[ RUN      ] CounterModelTest.DecrementDecreasesValue     [ OK ]
[ RUN      ] CounterModelTest.ResetSetsValueToZero        [ OK ]
[----------] 4 tests from CounterControllerTest
[ RUN      ] CounterControllerTest.IncrementRendersOne              [ OK ]
[ RUN      ] CounterControllerTest.DecrementRendersCorrectValue     [ OK ]
[ RUN      ] CounterControllerTest.ResetRendersZero                 [ OK ]
[ RUN      ] CounterControllerTest.SequentialActionsCallRenderInOrder [ OK ]
[  PASSED  ] 8 tests.
```

#### 테스트 케이스 목록

| 테스트 스위트 | 테스트 이름 | 검증 내용 |
|--------------|------------|---------|
| `CounterModelTest` | `InitialValueIsZero` | 초기값 0 |
| `CounterModelTest` | `IncrementIncreasesValue` | increment 후 +1 |
| `CounterModelTest` | `DecrementDecreasesValue` | decrement 후 -1 |
| `CounterModelTest` | `ResetSetsValueToZero` | reset 후 0 |
| `CounterControllerTest` | `IncrementRendersOne` | MockView로 render(1) 호출 확인 |
| `CounterControllerTest` | `DecrementRendersCorrectValue` | MockView로 render(0) 호출 확인 |
| `CounterControllerTest` | `ResetRendersZero` | MockView로 render(0) 호출 확인 |
| `CounterControllerTest` | `SequentialActionsCallRenderInOrder` | 연속 명령의 render 호출 순서 검증 |

`CounterControllerTest`는 `MockView`(gmock)를 주입해 실제 콘솔 출력 없이 Controller 로직만 격리 검증합니다.

---

### Release 모드 — 인터랙티브 콘솔 UI

`#else` 블록이 활성화됩니다. 실행 시 메뉴가 표시되며 키보드로 직접 조작할 수 있습니다.

```
=========================================
         MVC Counter Application
=========================================
Initial  [View] Counter = 0

  [+]  Increment
  [-]  Decrement
  [r]  Reset
  [q]  Quit

Command >
```

#### 조작 키

| 키 | 동작 |
|----|------|
| `+` | 카운터 +1 |
| `-` | 카운터 -1 |
| `r` | 카운터 0으로 리셋 |
| `q` | 프로그램 종료 |

#### 실행 예시

```
Command > +
>> Increment  [View] Counter = 1
Command > +
>> Increment  [View] Counter = 2
Command > -
>> Decrement  [View] Counter = 1
Command > r
>> Reset      [View] Counter = 0
Command > q

Bye!
```

---

## 코드 분기 포인트

MVC 로직 파일(`CounterModel`, `CounterController`, `ConsoleView`)은 두 모드가 공유합니다.  
`main.cpp` 한 곳의 전처리기 분기로 모드가 전환됩니다.

```cpp
#ifdef _DEBUG
    // gmock/gtest 테스트 코드 + int main(int argc, char** argv)
#else
    // 인터랙티브 콘솔 UI + int main()
#endif
```
