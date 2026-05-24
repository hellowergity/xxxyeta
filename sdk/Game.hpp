#pragma once

#include <math.h>
#include <string>
#include <cstdint>
#include <Windows.h>
#include <TlHelp32.h>

#define ProcessName "StandRise.exe"
#define DllName     "GameAssembly.dll"

#define CameraViewMatrix  0x100
#define TransformAccess   0x38
#define TransformPosition 0x90

namespace Game
{
  static float ScreenWidth  = 0.0f;
  static float ScreenHeight = 0.0f;

  inline DWORD ProcessID()
  {
    static DWORD processID = 0;

    if (!processID) {
      HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);
      if (snapshot == INVALID_HANDLE_VALUE) return 0;
      
      PROCESSENTRY32 PE32;
      PE32.dwSize = sizeof(PROCESSENTRY32);
      
      if (!Process32First(snapshot, &PE32)) {
        CloseHandle(snapshot);
        return 0;
      }
      
      do {
        if (strcmp(PE32.szExeFile, ProcessName) == 0) {
          processID = PE32.th32ProcessID;
          break;
        }
      } while (Process32Next(snapshot, &PE32));
      
      CloseHandle(snapshot);
    }
    
    return processID;
  }

  inline std::uintptr_t Assembly()
  {
    static std::uintptr_t assembly = 0;
    
    if (!assembly) {
      const auto processID = ProcessID();
      if (!processID) return 0;

      HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, processID);
      
      MODULEENTRY32 entry;
      entry.dwSize = sizeof(MODULEENTRY32);
      
      if (!Module32First(snapshot, &entry)) {
        CloseHandle(snapshot);
        return 0;
      }
      
      do {
        if (!strcmp(entry.szModule, DllName)) {
          assembly = reinterpret_cast<std::uintptr_t>(entry.modBaseAddr);
          break;
        }
      } while (Module32Next(snapshot, &entry));

      CloseHandle(snapshot);
    }

    return assembly;
  }

  inline HANDLE MemoryHandle()
  {
    static HANDLE handle = NULL;

    if (!handle) {
      handle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, ProcessID());
    }

    return handle;
  }

  template <typename T = std::uintptr_t>
  inline T Read(const std::uintptr_t address)
  {
    if (!address) return {};

    T result{};
    ReadProcessMemory(MemoryHandle(), reinterpret_cast<PBYTE*>(address), &result, sizeof(T), NULL);
    return result;
  }

  template <typename T>
  inline void Write(const std::uintptr_t address, const T value)
  {
    if (!address) return;
    WriteProcessMemory(MemoryHandle(), reinterpret_cast<PBYTE*>(address), &value, sizeof(T), NULL);
  }

  struct Vector3
  {
    float x, y, z;

    bool Zero() const {
      return x == 0.0f && y == 0.0f && z == 0.0f;
    }

    float Dot(const Vector3 vector) const {
      return x * vector.x + y * vector.y + z * vector.z;
    }
    
    float Distance(const Vector3 vector) const {
      Vector3 delta = *this;

      delta.x -= vector.x;
      delta.y -= vector.y;
      delta.z -= vector.z;

      return sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    }
  };

  struct Vector2
  {
    float x, y;
    
    float Distance(const Vector3 vector) const {
      Vector2 delta = *this;

      delta.x -= vector.x;
      delta.y -= vector.y;

      return sqrtf(delta.x * delta.x + delta.y * delta.y);
    }
  };

  struct UnityObject
  {
    void* klass;
    void* monitor;
  };

  struct Il2CppObject
  {
    UnityObject baseObject;
    void* cachedPtr;
  };

  struct Array
  {
    UnityObject parent;
    void* bounds;
    int   capacity;
    void* items;

    inline int Capacity()
    {
      const auto pointer = reinterpret_cast<std::uintptr_t>(this);
      return Read<int>(pointer + offsetof(Array, capacity));
    }
  };

  template <typename TK, typename TV>
  struct Dictionary
  {
    struct Entry
    {
      int   hash;
      int   next;
      void* key;
      void* value;

      inline TK Key()
      {
        const auto pointer = reinterpret_cast<std::uintptr_t>(this);
        return Read<TK>(pointer + offsetof(Entry, key));
      }

      inline TV Value()
      {
        const auto pointer = reinterpret_cast<std::uintptr_t>(this);
        return Read<TV>(pointer + offsetof(Entry, value));
      }
    };

    UnityObject parent;
    void* buckets;
    void* entries;
    int   count;

    inline int Count()
    {
      const auto pointer = reinterpret_cast<std::uintptr_t>(this);
      return Read<int>(pointer + offsetof(Dictionary, count));
    }

    inline Entry* GetEntryAt(int index)
    {
      const auto pointer = reinterpret_cast<std::uintptr_t>(this);
      const auto table = Read(pointer + offsetof(Dictionary, entries));
      if (!table) return nullptr;

      //table.items[i]
      return reinterpret_cast<Entry*>(table + offsetof(Array, items) + (index * sizeof(Entry)));
    }
  };

  struct String
  {
    UnityObject parent;
    int length;
    char chars[1];

    inline std::string Get()
    {
      const auto pointer = reinterpret_cast<std::uintptr_t>(this);
      const int size = Read<int>(pointer + offsetof(String, length));
      if (!size) return "";

      std::string result;
      result.reserve(size);

      const int totalSize = size * 2;
      BYTE* buffer = new BYTE[totalSize]; 
      const auto address = reinterpret_cast<void*>(pointer + offsetof(String, chars));

      if (ReadProcessMemory(MemoryHandle(), reinterpret_cast<void*>(address), buffer, totalSize, NULL)) {
        for (int i = 0; i < size; i++) {
          const auto symbol = static_cast<char>(buffer[i * 2]);
          if (symbol != '\0') result.push_back(symbol);
        }
      }

      delete[] buffer;
      return result;
    }
  };

  struct Camera
  {
    struct Matrix
    {
      float m00, m01, m02, m03;
      float m10, m11, m12, m13;
      float m20, m21, m22, m23;
      float m30, m31, m32, m33;
    };

    inline bool OutOfScreen(const Vector3 position) {
      return position.z < 0.98f;
    }

    inline Vector3 WorldToScreen(const Vector3 position)
    {
      const auto pointer = reinterpret_cast<std::uintptr_t>(this);
      const auto cachedPtr = Read(pointer + offsetof(Il2CppObject, cachedPtr));
      if (!cachedPtr) return {};

      const auto matrix = Read<Matrix>(cachedPtr + CameraViewMatrix);

      const auto transform = Vector3(matrix.m03, matrix.m13, matrix.m23);
      const auto right = Vector3(matrix.m00, matrix.m10, matrix.m20);
      const auto up = Vector3(matrix.m01, matrix.m11, matrix.m21);

      const auto y = up.Dot(position) + matrix.m31;
      const auto x = right.Dot(position) + matrix.m30;
      const auto w = transform.Dot(position) + matrix.m33;

      return {
        ScreenWidth  / 2.0f * (1.0f + x / w),
        ScreenHeight / 2.0f * (1.0f - y / w),
        w
      };
    }
  };

  struct Transform
  {
    inline Vector3 Position()
    {
      const auto pointer = reinterpret_cast<std::uintptr_t>(this);
      const auto cachedPtr = Read(pointer + offsetof(Il2CppObject, cachedPtr));
      if (!cachedPtr) return {};

      const auto transformAccess = Read(cachedPtr + TransformAccess);
      if (!transformAccess) return {};

      return Read<Vector3>(transformAccess + TransformPosition);
    }
  };
}