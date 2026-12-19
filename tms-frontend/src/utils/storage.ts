/**
 * 本地存储封装
 * 统一加上项目前缀，避免与其它应用的存储键冲突，并处理 JSON 序列化与解析异常
 */

/** 存储键前缀 */
const STORAGE_PREFIX = 'tms:'

/**
 * 写入本地存储
 * @param key 存储键（不含前缀）
 * @param value 存储值，复杂对象会被序列化为 JSON
 */
export function setStorage(key: string, value: unknown): void {
  try {
    window.localStorage.setItem(STORAGE_PREFIX + key, JSON.stringify(value))
  } catch (err) {
    console.error('写入本地存储失败:', err)
  }
}

/**
 * 读取本地存储
 * @param key 存储键（不含前缀）
 * @param defaultValue 读取失败或数据为空时的默认值
 * @returns 读取到的值
 */
export function getStorage<T>(key: string, defaultValue: T): T {
  try {
    const text = window.localStorage.getItem(STORAGE_PREFIX + key)
    if (text === null) return defaultValue
    return JSON.parse(text) as T
  } catch (err) {
    console.error('读取本地存储失败:', err)
    return defaultValue
  }
}

/**
 * 移除本地存储
 * @param key 存储键（不含前缀）
 */
export function removeStorage(key: string): void {
  try {
    window.localStorage.removeItem(STORAGE_PREFIX + key)
  } catch (err) {
    console.error('移除本地存储失败:', err)
  }
}
