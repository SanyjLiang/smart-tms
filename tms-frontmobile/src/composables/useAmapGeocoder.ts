import type { AmapAddress, AmapPoint, AmapSelectedLocation } from '@/composables/types/amap'

/**
 * 高德 Geocoder 插件的最小类型声明。
 *
 * 只声明当前组件实际使用到的字段，避免把第三方全局类型泄漏到业务代码。
 */
interface AmapAddressComponent {
  /** 城市；高德可能返回字符串或字符串数组。 */
  city?: string | string[]
  /** 区县。 */
  district?: string
  /** 省级行政区。 */
  province?: string
  /** 街道。 */
  street?: string
  /** 门牌号。 */
  streetNumber?: string
  /** 乡镇或街道行政区。 */
  township?: string
}

/** 高德地址查询的原始返回结构。 */
interface AmapGeocoderResult {
  /** 正向查询返回的候选地址列表。 */
  geocodes?: Array<{
    /** 命中地址的行政区信息。 */
    addressComponent?: AmapAddressComponent
    /** 命中地址的格式化文本。 */
    formattedAddress?: string
    /** 命中地址的坐标对象。 */
    location?: {
      /** 纬度。 */
      lat?: number | string
      /** 经度。 */
      lng?: number | string
    }
  }>
  /** 高德查询状态说明。 */
  info?: string
  /** 反向查询返回的地址信息。 */
  regeocode?: {
    /** 行政区字段。 */
    addressComponent?: AmapAddressComponent
    /** 格式化地址。 */
    formattedAddress?: string
  }
}

/** 高德 Geocoder 实例需要的方法。 */
interface AmapGeocoder {
  /** 根据坐标查询地址。 */
  getAddress: (
    location: [number, number],
    callback: (status: string, result: AmapGeocoderResult) => void,
  ) => void
  /** 根据地址查询坐标。 */
  getLocation: (
    address: string,
    callback: (status: string, result: AmapGeocoderResult) => void,
  ) => void
}

/** H5 全局 `window.AMap` 的当前所需能力。 */
interface AmapGlobal {
  /** 地图 Key 加载完成后可用的 Geocoder 构造函数。 */
  Geocoder?: new (options?: { city?: string, extensions?: 'all' | 'base', radius?: number }) => AmapGeocoder
  /** 按需加载高德插件。 */
  plugin?: (plugin: string, callback: () => void) => void
}

/**
 * 提供高德正向与反向地理编码能力。
 *
 * 当前实现依赖 H5 环境中的 `window.AMap.Geocoder`。App 和小程序如需完整地址能力，
 * 应在此 composable 内按平台接入对应的原生地理编码服务。
 */
export function useAmapGeocoder() {
  /** 当前是否正在执行地理编码请求。 */
  const loading = ref(false)
  /** 最近一次地理编码错误文案。 */
  const errorMessage = ref('')
  /** 复用的高德 Geocoder 实例。 */
  let geocoder: AmapGeocoder | null = null

  /**
   * 确保高德 Geocoder 插件已加载，并复用一个 Geocoder 实例。
   *
   * 插件通过 `AMap.plugin` 按需加载，避免在地图尚未初始化时直接构造实例。
   */
  async function ensureGeocoder() {
    // #ifdef H5
    if (geocoder)
      return geocoder

    const amap = (window as Window & { AMap?: AmapGlobal }).AMap
    if (!amap)
      throw new Error('高德地图 API 尚未加载')

    if (!amap.Geocoder) {
      const loadPlugin = amap.plugin
      if (!loadPlugin)
        throw new Error('高德地图插件加载器不可用')

      await new Promise<void>((resolve, reject) => {
        loadPlugin('AMap.Geocoder', () => {
          if (amap.Geocoder)
            resolve()
          else
            reject(new Error('高德地址解析插件加载失败'))
        })
      })
    }

    const Geocoder = amap.Geocoder
    if (!Geocoder)
      throw new Error('高德地址解析插件不可用')
    geocoder = new Geocoder({
      city: '全国',
      extensions: 'all',
      radius: 1000,
    })
    return geocoder
    // #endif

    throw new Error('地址解析当前仅支持 H5')
  }

  /**
   * 将 GCJ-02 坐标转换为结构化地址。
   *
   * @param point 需要解析的坐标
   * @returns 高德返回的格式化地址和行政区信息
   */
  async function reverseGeocode(point: AmapPoint) {
    loading.value = true
    errorMessage.value = ''

    try {
      const currentGeocoder = await ensureGeocoder()
      return await new Promise<AmapAddress>((resolve, reject) => {
        currentGeocoder.getAddress([point.longitude, point.latitude], (status, result) => {
          if (status !== 'complete') {
            reject(new Error(result.info || '高德地址解析失败'))
            return
          }

          const component = result.regeocode?.addressComponent
          const city = Array.isArray(component?.city)
            ? component.city.join('')
            : component?.city
          const fallbackAddress = [
            component?.province,
            city,
            component?.district,
            component?.township,
            component?.street,
            component?.streetNumber,
          ].filter(Boolean).join('')

          const formattedAddress = result.regeocode?.formattedAddress || fallbackAddress
          if (!formattedAddress) {
            reject(new Error('未解析到地址'))
            return
          }

          resolve({
            city,
            district: component?.district,
            formattedAddress,
            province: component?.province,
            street: component?.street,
            streetNumber: component?.streetNumber,
            township: component?.township,
          })
        })
      })
    }
    catch (error) {
      errorMessage.value = error instanceof Error ? error.message : '地址解析失败'
      throw error
    }
    finally {
      loading.value = false
    }
  }

  /**
   * 将用户输入的地址或地标转换为可定位坐标。
   *
   * 高德可能返回多个候选点，当前组件采用第一个匹配结果。
   *
   * @param address 城市、区县、地标或详细地址
   * @returns 格式化地址与 GCJ-02 坐标
   */
  async function geocode(address: string) {
    loading.value = true
    errorMessage.value = ''

    try {
      const currentGeocoder = await ensureGeocoder()
      return await new Promise<AmapSelectedLocation>((resolve, reject) => {
        currentGeocoder.getLocation(address, (status, result) => {
          if (status !== 'complete') {
            reject(new Error(result.info || '地址搜索失败'))
            return
          }

          const item = result.geocodes?.[0]
          const latitude = Number(item?.location?.lat)
          const longitude = Number(item?.location?.lng)
          if (!item || !Number.isFinite(latitude) || !Number.isFinite(longitude)) {
            reject(new Error('未找到匹配的地址'))
            return
          }

          resolve({
            address: item.formattedAddress || address,
            latitude,
            longitude,
          })
        })
      })
    }
    catch (error) {
      errorMessage.value = error instanceof Error ? error.message : '地址搜索失败'
      throw error
    }
    finally {
      loading.value = false
    }
  }

  return {
    errorMessage,
    geocode,
    loading,
    reverseGeocode,
  }
}
