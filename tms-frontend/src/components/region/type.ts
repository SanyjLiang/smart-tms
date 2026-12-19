export type RegionCodePath = [provinceCode: string, cityCode: string, districtCode: string]

export type RegionOption = {
  value: string
  label: string
  children?: RegionOption[]
}
