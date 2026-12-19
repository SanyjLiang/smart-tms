/**
 * 契约形态的假数据（**mock 即契约**）。
 *
 * 字段名 / 类型 / 命名风格全部按后端 `c1.openapi.json` 写，
 * 页面只能经 `./adapters` 拿到视图模型 —— 这样 mock 与真实接口走的是同一套映射，
 * 不会出现「mock 里跑得好、联调时字段对不上」的老问题。
 *
 * 少量标记 `mock 扩展` 的字段是后端 DTO 尚未下发、但原型需要展示的（评审 P2），
 * 仅用于本地验收原型；后端补齐后删掉标记即可，页面无需改动。
 */
import type {
  CostCategoryDTO,
  DataSelectionNameDTO,
  GoodsHandleRecordDetailDTO,
  GoodsHandleRecordDTO,
  OilCardDTO,
  WaitFlowDTO,
  Waybill,
  WaybillDetail,
  WaybillDTO,
  WaybillListDTO,
} from './types'
import { readMockSnapshot, saveMockSnapshot } from './mock-store'
import { COST_TYPE, FLOW_AUDIT_STATUS, GOODS_UNIT, PAY_MODE, PAY_STATUS, WAYBILL_STATUS } from './types'

/** 图片占位（真实地址，附件字符串既是 fileKey 也是可直接访问的 URL） */
function pic(seed: string): string {
  return `https://picsum.photos/seed/${seed}/900/1200`
}

/* ==========================================================================
 * 运单列表（GET /waybill/query-all → data.rows: WaybillListDTO[]）
 * ========================================================================== */

type WaybillRowMock = WaybillListDTO & Partial<Omit<Waybill, 'waybillId' | 'waybillNumber' | 'waybillStatus'>>

export const MOCK_WAYBILL_LIST: WaybillRowMock[] = [
  {
    waybillId: 1,
    waybillNumber: 'TYD202610220005',
    shortName: '易运科技',
    vehicleNumber: '川GS1021',
    waybillStatus: WAYBILL_STATUS.TRANSPORT,
    remark: '客户要求上午到厂，注意时效。',
    // ---- mock 扩展（后端列表 DTO 暂缺，评审 P2）----
    orderNo: 'TDD202610220003',
    leadSealNumber: 'SEAL-0086231',
    fleetName: '淄博宏运车队',
    driverName: '张翠山',
    driverTelephone: '13500000001',
    vehicleId: 'v1',
    placingLocation: '河南省洛阳市涧西区武汉路街道河南柴油机重工有限责任公司（中州路店）',
    unloadingLocation: '河南省洛阳市洛龙区古城街道洛阳轴承控股有限公司（关林路店）',
    payStatus: PAY_STATUS.NO_APPLY,
    loadTime: '2026-10-22 09:00:00',
    unloadTime: '2026-10-23 18:00:00',
    createTime: '2026-10-21 15:25:46',
  },
  {
    waybillId: 2,
    waybillNumber: 'TYD202610210004',
    shortName: '速运科技',
    vehicleNumber: '川GS1022',
    waybillStatus: WAYBILL_STATUS.COMPLETE,
    completeTime: '2026-10-23 20:05:00',
    orderNo: 'TDD202610210006',
    fleetName: '淄博宏运车队',
    driverName: '成昆',
    driverTelephone: '17500000001',
    vehicleId: 'v2',
    placingLocation: '河南省洛阳市嵩县田湖镇产业集聚区 6 号',
    unloadingLocation: '广东省佛山市三水区乐平镇工业大道 18 号',
    payStatus: PAY_STATUS.PAID,
    loadTime: '2026-10-21 08:00:00',
    createTime: '2026-10-20 10:12:00',
  },
  {
    waybillId: 3,
    waybillNumber: 'TYD202610170003',
    shortName: '易运科技',
    vehicleNumber: '川GS1020',
    waybillStatus: WAYBILL_STATUS.COMPLETE,
    completeTime: '2026-10-19 09:30:00',
    orderNo: 'TDD202610170002',
    driverName: '张无忌',
    driverTelephone: '13500000002',
    vehicleId: 'v3',
    placingLocation: '河南省郑州市金水区花园路 128 号',
    unloadingLocation: '陕西省西安市雁塔区科技路 46 号',
    payStatus: PAY_STATUS.NO_APPLY,
    createTime: '2026-10-16 09:20:00',
  },
  {
    waybillId: 4,
    waybillNumber: 'TYD202610160006',
    shortName: '中达物流',
    vehicleNumber: '川GS1019',
    waybillStatus: WAYBILL_STATUS.WAIT_RECEIVE,
    orderNo: 'TDD202610160004',
    driverName: '欧锋',
    driverTelephone: '17500000002',
    vehicleId: 'v4',
    placingLocation: '四川省成都市青白江区城厢镇物流大道 9 号',
    unloadingLocation: '云南省昆明市官渡区关上街道春城路 266 号',
    payStatus: PAY_STATUS.NO_APPLY,
    createTime: '2026-10-16 07:40:00',
  },
  {
    waybillId: 5,
    waybillNumber: 'TYD202610120002',
    shortName: '顺达物流',
    vehicleNumber: '豫R·1234S',
    waybillStatus: WAYBILL_STATUS.CANCEL,
    remark: '货主临时取消，运单作废。',
    driverName: '欧阳',
    vehicleId: 'v5',
    placingLocation: '浙江省宁波市北仑区港区大道 1 号',
    unloadingLocation: '浙江省杭州市余杭区文一西路 9 号',
    payStatus: PAY_STATUS.NO_APPLY,
    createTime: '2026-10-12 14:00:00',
  },
  {
    waybillId: 6,
    waybillNumber: 'TYD202610100008',
    shortName: '华铁供应链',
    vehicleNumber: '川GS1018',
    waybillStatus: WAYBILL_STATUS.TRANSPORT,
    orderNo: 'TDD202610100011',
    fleetName: '洛阳联运车队',
    driverName: '张无忌',
    driverTelephone: '13500000002',
    vehicleId: 'v3',
    placingLocation: '湖南省长沙市雨花区洞井街道万家丽南路 218 号',
    unloadingLocation: '河南省洛阳市嵩县田湖镇产业集聚区 6 号',
    payStatus: PAY_STATUS.NO_APPLY,
    createTime: '2026-10-10 11:05:00',
  },
  {
    waybillId: 7,
    waybillNumber: 'TYD202610080011',
    shortName: '精密机械',
    vehicleNumber: '川GS1017',
    waybillStatus: WAYBILL_STATUS.COMPLETE,
    completeTime: '2026-10-09 19:20:00',
    driverName: '欧锋',
    driverTelephone: '17500000002',
    vehicleId: 'v4',
    placingLocation: '山东省青岛市黄岛区前湾港路 6 号',
    unloadingLocation: '河南省郑州市中原区中原西路 233 号',
    payStatus: PAY_STATUS.PAID,
    createTime: '2026-10-08 08:30:00',
  },
  {
    waybillId: 8,
    waybillNumber: 'TYD202610050001',
    shortName: '易运科技',
    vehicleNumber: '川GS1016',
    waybillStatus: WAYBILL_STATUS.COMPLETE,
    completeTime: '2026-10-06 15:10:00',
    driverName: '张翠山',
    driverTelephone: '13500000001',
    vehicleId: 'v1',
    placingLocation: '河南省洛阳市嵩县田湖镇产业集聚区 6 号',
    unloadingLocation: '广东省佛山市三水区乐平镇工业大道 18 号',
    payStatus: PAY_STATUS.NO_APPLY,
    createTime: '2026-10-05 09:00:00',
  },
  {
    // 专门留给「装货 + 卸货 各提交一次」的联调运单：运输中、且还没有任何装卸货记录
    waybillId: 9,
    waybillNumber: 'TYD202610240001',
    shortName: '易运科技',
    vehicleNumber: '川GS1018',
    waybillStatus: WAYBILL_STATUS.TRANSPORT,
    driverName: '张翠山',
    driverTelephone: '13500000001',
    vehicleId: 'v6',
    fleetName: '淄博宏运车队',
    placingLocation: '河南省洛阳市涧西区武汉路街道河南柴油机重工有限责任公司（中州路店）',
    unloadingLocation: '河南省洛阳市洛龙区古城街道洛阳轴承控股有限公司（关林路店）',
    payStatus: PAY_STATUS.NO_APPLY,
    createTime: '2026-10-24 08:00:00',
  },
  /* ---- 以下 14 条用于演示分页：列表共 23 条，pageSize=10 → 3 页（10/10/3） ---- */
  {
    waybillId: 10,
    waybillNumber: 'TYD202610230007',
    shortName: '速运科技',
    vehicleNumber: '川GS1022',
    waybillStatus: WAYBILL_STATUS.TRANSPORT,
    driverName: '李慕白',
    driverTelephone: '13500000002',
    vehicleId: 'v2',
    fleetName: '淄博宏运车队',
    placingLocation: '山东省淄博市张店区房镇镇工业园 3 号',
    unloadingLocation: '江苏省苏州市吴江区盛泽镇纺织路 27 号',
    payStatus: PAY_STATUS.NO_APPLY,
    loadTime: '2026-10-23 10:12:00',
    createTime: '2026-10-23 09:20:00',
  },
  {
    waybillId: 11,
    waybillNumber: 'TYD202610230006',
    shortName: '零壹物流',
    vehicleNumber: '川GS1023',
    waybillStatus: WAYBILL_STATUS.TRANSPORT,
    driverName: '王语嫣',
    driverTelephone: '13500000003',
    vehicleId: 'v3',
    fleetName: '淄博宏运车队',
    placingLocation: '河南省郑州市金水区东风路 12 号',
    unloadingLocation: '湖北省武汉市东西湖区金银湖街道革新大道 66 号',
    payStatus: PAY_STATUS.NO_APPLY,
    loadTime: '2026-10-23 08:40:00',
    createTime: '2026-10-23 08:05:00',
  },
  {
    waybillId: 12,
    waybillNumber: 'TYD202610220004',
    shortName: '鸿运达物流',
    vehicleNumber: '豫R8K6S',
    waybillStatus: WAYBILL_STATUS.TRANSPORT,
    driverName: '乔峰',
    driverTelephone: '13500000004',
    vehicleId: 'v4',
    fleetName: '鸿运车队',
    placingLocation: '河北省石家庄市桥西区中山路 88 号',
    unloadingLocation: '天津市滨海新区新港街道港城大道 9 号',
    payStatus: PAY_STATUS.NO_APPLY,
    loadTime: '2026-10-22 17:05:00',
    createTime: '2026-10-22 16:30:00',
  },
  {
    waybillId: 13,
    waybillNumber: 'TYD202610210003',
    shortName: '易运科技',
    vehicleNumber: '川GS1024',
    waybillStatus: WAYBILL_STATUS.WAIT_RECEIVE,
    driverName: '虚竹',
    driverTelephone: '13500000005',
    vehicleId: 'v5',
    fleetName: '淄博宏运车队',
    placingLocation: '河南省洛阳市西工区王城大道 100 号',
    unloadingLocation: '陕西省西安市未央区凤城八路 16 号',
    payStatus: PAY_STATUS.NO_APPLY,
    createTime: '2026-10-21 09:30:00',
  },
  {
    waybillId: 14,
    waybillNumber: 'TYD202610200009',
    shortName: '速运科技',
    vehicleNumber: '川GS1025',
    waybillStatus: WAYBILL_STATUS.WAIT_RECEIVE,
    driverName: '段誉',
    driverTelephone: '13500000006',
    vehicleId: 'v2',
    fleetName: '淄博宏运车队',
    placingLocation: '四川省成都市双流区西航港街道物流大道 6 号',
    unloadingLocation: '重庆市渝北区人和街道黄山大道 21 号',
    payStatus: PAY_STATUS.NO_APPLY,
    createTime: '2026-10-20 14:20:00',
  },
  {
    waybillId: 15,
    waybillNumber: 'TYD202610190004',
    shortName: '零壹物流',
    vehicleNumber: '川GS1026',
    waybillStatus: WAYBILL_STATUS.WAIT_RECEIVE,
    driverName: '阿朱',
    driverTelephone: '13500000007',
    vehicleId: 'v3',
    fleetName: '鸿运车队',
    placingLocation: '广东省广州市白云区太和镇兴太三路 33 号',
    unloadingLocation: '广西壮族自治区南宁市西乡塘区安吉大道 45 号',
    payStatus: PAY_STATUS.NO_APPLY,
    createTime: '2026-10-19 11:00:00',
  },
  {
    waybillId: 16,
    waybillNumber: 'TYD202610180002',
    shortName: '鸿运达物流',
    vehicleNumber: '豫B8K6S',
    waybillStatus: WAYBILL_STATUS.COMPLETE,
    completeTime: '2026-10-19 09:00:00',
    driverName: '黄蓉',
    driverTelephone: '13500000008',
    vehicleId: 'v4',
    fleetName: '鸿运车队',
    placingLocation: '江苏省南京市江宁区秣陵街道天元中路 128 号',
    unloadingLocation: '浙江省杭州市余杭区仓前街道文一西路 969 号',
    payStatus: PAY_STATUS.PAID,
    loadTime: '2026-10-18 16:45:00',
    createTime: '2026-10-18 15:20:00',
  },
  {
    waybillId: 17,
    waybillNumber: 'TYD202610170008',
    shortName: '易运科技',
    vehicleNumber: '川GS1027',
    waybillStatus: WAYBILL_STATUS.COMPLETE,
    completeTime: '2026-10-18 10:20:00',
    driverName: '郭靖',
    driverTelephone: '13500000009',
    vehicleId: 'v5',
    fleetName: '淄博宏运车队',
    placingLocation: '河南省漯河市源汇区湘江路 17 号',
    unloadingLocation: '安徽省合肥市包河区繁华大道 68 号',
    payStatus: PAY_STATUS.PAID,
    loadTime: '2026-10-17 08:15:00',
    createTime: '2026-10-17 07:40:00',
  },
  {
    waybillId: 18,
    waybillNumber: 'TYD202610160004',
    shortName: '速运科技',
    vehicleNumber: '川GS1028',
    waybillStatus: WAYBILL_STATUS.COMPLETE,
    completeTime: '2026-10-17 19:30:00',
    driverName: '杨过',
    driverTelephone: '13500000010',
    vehicleId: 'v2',
    fleetName: '淄博宏运车队',
    placingLocation: '河南省南阳市宛城区仲景路 8 号',
    unloadingLocation: '湖北省襄阳市襄州区航空路 39 号',
    payStatus: PAY_STATUS.NO_APPLY,
    loadTime: '2026-10-16 13:05:00',
    createTime: '2026-10-16 12:10:00',
  },
  {
    waybillId: 19,
    waybillNumber: 'TYD202610150010',
    shortName: '零壹物流',
    vehicleNumber: '川GS1029',
    waybillStatus: WAYBILL_STATUS.COMPLETE,
    completeTime: '2026-10-16 08:50:00',
    driverName: '小龙女',
    driverTelephone: '13500000011',
    vehicleId: 'v3',
    fleetName: '鸿运车队',
    placingLocation: '河南省开封市鼓楼区自由路 5 号',
    unloadingLocation: '山东省济南市历下区经十路 11001 号',
    payStatus: PAY_STATUS.NO_APPLY,
    loadTime: '2026-10-15 10:40:00',
    createTime: '2026-10-15 09:35:00',
  },
  {
    waybillId: 20,
    waybillNumber: 'TYD202610140005',
    shortName: '鸿运达物流',
    vehicleNumber: '豫A7788T',
    waybillStatus: WAYBILL_STATUS.CANCEL,
    driverName: '令狐冲',
    driverTelephone: '13500000012',
    vehicleId: 'v6',
    fleetName: '鸿运车队',
    placingLocation: '山西省太原市小店区平阳路 15 号',
    unloadingLocation: '内蒙古自治区呼和浩特市新城区新华大街 32 号',
    payStatus: PAY_STATUS.NO_APPLY,
    remark: '客户取消订单，运单作废',
    createTime: '2026-10-14 15:22:00',
  },
  {
    waybillId: 21,
    waybillNumber: 'TYD202610130003',
    shortName: '易运科技',
    vehicleNumber: '川GS1030',
    waybillStatus: WAYBILL_STATUS.CANCEL,
    driverName: '任盈盈',
    driverTelephone: '13500000013',
    vehicleId: 'v1',
    fleetName: '淄博宏运车队',
    placingLocation: '河南省许昌市魏都区八一路 22 号',
    unloadingLocation: '河南省周口市川汇区交通路 46 号',
    payStatus: PAY_STATUS.NO_APPLY,
    createTime: '2026-10-13 09:10:00',
  },
  {
    waybillId: 22,
    waybillNumber: 'TYD202610120001',
    shortName: '速运科技',
    vehicleNumber: '川GS1031',
    waybillStatus: WAYBILL_STATUS.TRANSPORT,
    driverName: '张无忌',
    driverTelephone: '13500000014',
    vehicleId: 'v4',
    fleetName: '鸿运车队',
    placingLocation: '河南省平顶山市新华区建设路 77 号',
    unloadingLocation: '江苏省徐州市云龙区和平大道 108 号',
    payStatus: PAY_STATUS.NO_APPLY,
    loadTime: '2026-10-12 07:55:00',
    createTime: '2026-10-12 07:10:00',
  },
  {
    waybillId: 23,
    waybillNumber: 'TYD202610110007',
    shortName: '零壹物流',
    vehicleNumber: '川GS1032',
    waybillStatus: WAYBILL_STATUS.TRANSPORT,
    driverName: '赵敏',
    driverTelephone: '13500000015',
    vehicleId: 'v5',
    fleetName: '淄博宏运车队',
    placingLocation: '河南省驻马店市驿城区雪松路 19 号',
    unloadingLocation: '安徽省阜阳市颍州区颍州中路 51 号',
    payStatus: PAY_STATUS.NO_APPLY,
    loadTime: '2026-10-11 18:30:00',
    createTime: '2026-10-11 17:45:00',
  },
]

/* ==========================================================================
 * 运单详情（GET /waybill/query-one?waybillId= → WaybillDTO）
 * ========================================================================== */

type WaybillDetailMock = WaybillDTO & Partial<Omit<WaybillDetail, 'waybillId' | 'waybillNumber' | 'waybillStatus'>>

export const MOCK_WAYBILL_DETAILS: Record<string, WaybillDetailMock> = {
  1: {
    waybillId: 1,
    waybillNumber: 'TYD202610220005',
    waybillStatus: WAYBILL_STATUS.TRANSPORT,
    leadSealNumber: 'SEAL-0086231',
    order_No: 'TDD202610220003',
    fleetName: '淄博宏运车队',
    driverName: '张翠山',
    vehicleNumber: '川GS1021',
    // mock 扩展：详情 DTO 未下发车辆 ID（评审 P2），费用表单需要它带出车辆
    vehicleId: 'v1',
    payableAmount: '700.00',
    payStatus: PAY_STATUS.NO_APPLY,
    remark: '客户要求上午到厂，注意时效。',
    goodsInfoList: [
      { goodsType: '有色金属', goodsName: '螺纹钢', goodsUnit: GOODS_UNIT.TON, goodsQuantity: '5' },
    ],
    pathInfoList: [
      {
        handleType: 1,
        loadAddress: '河南省洛阳市涧西区武汉路街道河南柴油机重工有限责任公司（中州路店）',
        contactName: '张磊',
        contactPhone: '13800000011',
      },
      {
        handleType: 2,
        unloadAddress: '河南省洛阳市洛龙区古城街道洛阳轴承控股有限公司（关林路店）',
        contactName: '赵文',
        contactPhone: '13900000022',
      },
    ],
    goodsHandleRecordList: [
      {
        waybillId: 1,
        waybillVoucherId: 'v1',
        waybillPathId: 'p1',
        handleType: 1,
        handleTime: '2026-10-22 09:12:00',
        poundListQuantity: '32.50',
        voucherNumber: 2,
        sceneNumber: 1,
        poundListNumber: 1,
      },
    ],
  },
  2: {
    waybillId: 2,
    waybillNumber: 'TYD202610210004',
    waybillStatus: WAYBILL_STATUS.COMPLETE,
    leadSealNumber: 'SEAL-0086232',
    order_No: 'TDD202610210006',
    fleetName: '淄博宏运车队',
    driverName: '成昆',
    vehicleNumber: '川GS1022',
    vehicleId: 'v2',
    payableAmount: '960.00',
    payStatus: PAY_STATUS.PAID,
    remark: '卸货前先联系收货人。',
    goodsInfoList: [
      { goodsType: '集装箱', goodsName: '集装箱货物', goodsUnit: GOODS_UNIT.BOX, goodsQuantity: '1' },
    ],
    pathInfoList: [
      { handleType: 1, loadAddress: '河南省洛阳市嵩县田湖镇产业集聚区 6 号', contactName: '赵调' },
      { handleType: 2, unloadAddress: '广东省佛山市三水区乐平镇工业大道 18 号', contactName: '孙仓管' },
    ],
    goodsHandleRecordList: [
      {
        waybillId: 2,
        waybillVoucherId: 'v2',
        waybillPathId: 'p2',
        handleType: 1,
        handleTime: '2026-10-21 08:20:00',
        poundListQuantity: '28.00',
        voucherNumber: 1,
        sceneNumber: 1,
        poundListNumber: 1,
      },
      {
        waybillId: 2,
        waybillVoucherId: 'v3',
        waybillPathId: 'p3',
        handleType: 2,
        handleTime: '2026-10-23 17:40:00',
        poundListQuantity: '27.60',
        voucherNumber: 1,
        sceneNumber: 0,
        poundListNumber: 1,
      },
    ],
  },
  6: {
    waybillId: 6,
    waybillNumber: 'TYD202610100008',
    waybillStatus: WAYBILL_STATUS.TRANSPORT,
    leadSealNumber: '',
    order_No: 'TDD202610100011',
    fleetName: '洛阳联运车队',
    driverName: '张无忌',
    vehicleNumber: '川GS1018',
    vehicleId: 'v3',
    payableAmount: '1280.00',
    payStatus: PAY_STATUS.NO_APPLY,
    goodsInfoList: [
      { goodsType: '普货', goodsName: '钢材', goodsUnit: GOODS_UNIT.TON, goodsQuantity: '12' },
    ],
    pathInfoList: [
      { handleType: 1, loadAddress: '湖南省长沙市雨花区洞井街道万家丽南路 218 号', contactName: '李经理' },
      { handleType: 2, unloadAddress: '河南省洛阳市嵩县田湖镇产业集聚区 6 号', contactName: '王主管' },
    ],
    goodsHandleRecordList: [
      {
        waybillId: 6,
        waybillVoucherId: 'v4',
        waybillPathId: 'p4',
        handleType: 1,
        handleTime: '2026-10-10 12:05:00',
        poundListQuantity: '12.30',
        voucherNumber: 2,
        sceneNumber: 1,
        poundListNumber: 0,
      },
    ],
  },
}

/* ==========================================================================
 * 装卸货记录详情（GET /waybill/goodsrecord/query-one?waybillId=&waybillPathId=）
 * ========================================================================== */

function recordDetail(
  waybillId: number,
  waybillPathId: string,
  handleType: number,
  handleTime: string,
  poundListQuantity: string,
  voucher: string[],
  scene: string[],
  pound: string[],
): GoodsHandleRecordDetailDTO {
  return {
    waybillId,
    waybillVoucherId: `pv${waybillId}${waybillPathId}`,
    waybillPathId,
    handleType,
    handleTime,
    poundListQuantity,
    voucherNumber: voucher.length,
    sceneNumber: scene.length,
    poundListNumber: pound.length,
    // 后端下发的是**单个字符串**（评审 P1：上传是数组、下发是字符串），mock 也照此形态给，逗号分隔
    voucherAttachment: voucher.join(','),
    sceneAttachment: scene.join(','),
    poundListAttachment: pound.join(','),
  }
}

/** key = `${waybillId}:${waybillPathId}` */
export const MOCK_HANDLE_RECORD_DETAILS: Record<string, GoodsHandleRecordDetailDTO> = {
  '1:p1': recordDetail(
    1,
    'p1',
    1,
    '2026-10-22 09:12:00',
    '32.50',
    [pic('v1-load-1'), pic('v1-load-2')],
    [pic('v1-scene-1')],
    [pic('v1-pound-1')],
  ),
  '2:p2': recordDetail(
    2,
    'p2',
    1,
    '2026-10-21 08:20:00',
    '28.00',
    [pic('v2-load-1')],
    [pic('v2-scene-1')],
    [pic('v2-pound-1')],
  ),
  '2:p3': recordDetail(
    2,
    'p3',
    2,
    '2026-10-23 17:40:00',
    '27.60',
    [pic('v2-unload-1')],
    [],
    [pic('v2-pound-2')],
  ),
  '6:p4': recordDetail(
    6,
    'p4',
    1,
    '2026-10-10 12:05:00',
    '12.30',
    [pic('v6-load-1'), pic('v6-load-2')],
    [pic('v6-scene-1')],
    [],
  ),
}

/** 装卸货记录列表里「数量口径」的图片种子（详情未命中时兜底渲染） */
export const MOCK_HANDLE_RECORD_FALLBACK_IMAGE = pic('fallback-voucher')

/* ==========================================================================
 * 装卸货凭证的「写」：mock 里模拟后端 add/modify
 * ========================================================================== */

/** mock 落一条装卸货凭证的入参（图片已归一成字符串数组，与后端 add/modify 口径一致） */
export interface MockVoucherUpsert {
  waybillId: string
  /** 1 装货 / 2 卸货（后端 handleType） */
  handleType: number
  /** 编辑已有记录时带上的记录 ID */
  waybillVoucherId?: string
  waybillPathId?: string
  /** 三组图片的可访问地址（前端 FileVO.fileUrl/fileKey） */
  attachmentUrls: string[]
  sceneUrls: string[]
  poundUrls: string[]
  poundListQuantity?: number
  /** 上传时间 YYYY-MM-DD HH:mm:ss */
  createTime?: string
}

/* ==========================================================================
 * mock 落盘：页面改过的数据写进本地缓存，F5 之后还在（见 mock-store.ts）
 * ========================================================================== */

/** 把「可变的这部分 mock」快照到本地缓存；真接口接入后整块删掉 */
export function persistMockState(): void {
  saveMockSnapshot({
    rows: Object.fromEntries(MOCK_WAYBILL_LIST.map(row => [String(row.waybillId), {
      waybillStatus: row.waybillStatus,
      payStatus: row.payStatus,
      leadSealNumber: row.leadSealNumber,
      remark: row.remark,
      acceptTime: row.acceptTime,
      departTime: row.departTime,
    }])),
    records: Object.fromEntries(Object.entries(MOCK_WAYBILL_DETAILS).map(([key, detail]) => [
      key,
      detail.goodsHandleRecordList ?? [],
    ])),
    recordDetails: MOCK_HANDLE_RECORD_DETAILS,
  })
}

/** 启动时把上次落盘的改动合并回种子数据（没有缓存就什么都不做） */
export function restoreMockState(): void {
  const snapshot = readMockSnapshot()
  if (!snapshot)
    return

  for (const row of MOCK_WAYBILL_LIST) {
    const saved = snapshot.rows?.[String(row.waybillId)]
    if (saved)
      Object.assign(row, saved)
  }

  for (const [waybillId, list] of Object.entries(snapshot.records ?? {})) {
    const detail = ensureMockWaybillDetail(waybillId)
    if (detail && Array.isArray(list))
      detail.goodsHandleRecordList = list as GoodsHandleRecordDTO[]
  }

  if (snapshot.recordDetails && typeof snapshot.recordDetails === 'object')
    Object.assign(MOCK_HANDLE_RECORD_DETAILS, snapshot.recordDetails as Record<string, GoodsHandleRecordDetailDTO>)
}

/**
 * 把列表侧的状态改动同步到详情 mock（没有详情 mock 就跳过）。
 *
 * 否则会出现「列表已经运输完成/改了铅封号，点进详情还是旧值」这种 mock 内不一致。
 */
export function patchMockWaybillDetail(
  waybillId: string,
  patch: Partial<WaybillDetailMock>,
): void {
  const hit = MOCK_WAYBILL_DETAILS[String(waybillId)]
  if (hit)
    Object.assign(hit, patch)
  persistMockState()
}

/**
 * 取该运单的 detail mock；没有就按列表行补一份。
 *
 * 之前只在 `MOCK_WAYBILL_DETAILS` 里已有 mock 的运单上提交才会落库，
 * 换一张没写死详情的运单（比如新加的运单 9）提交后回详情还是空的 —— 这里补上兜底。
 */
export function ensureMockWaybillDetail(waybillId: string): WaybillDetailMock | undefined {
  const key = String(waybillId)
  const existing = MOCK_WAYBILL_DETAILS[key]
  if (existing)
    return existing

  const row = MOCK_WAYBILL_LIST.find(item => String(item.waybillId) === key)
  if (!row)
    return undefined

  const created: WaybillDetailMock = {
    waybillId: row.waybillId,
    waybillNumber: row.waybillNumber,
    waybillStatus: row.waybillStatus,
    leadSealNumber: row.leadSealNumber,
    order_No: row.orderNo,
    fleetName: row.fleetName,
    driverName: row.driverName,
    vehicleNumber: row.vehicleNumber,
    vehicleId: row.vehicleId,
    payableAmount: '0.00',
    payStatus: row.payStatus,
    remark: row.remark,
    goodsInfoList: [],
    // 列表行里有装卸地点就补成线路，详情页不至于「暂无线路信息」
    pathInfoList: [
      ...(row.placingLocation ? [{ handleType: 1, loadAddress: row.placingLocation }] : []),
      ...(row.unloadingLocation ? [{ handleType: 2, unloadAddress: row.unloadingLocation }] : []),
    ],
    goodsHandleRecordList: [],
  }
  MOCK_WAYBILL_DETAILS[key] = created
  return created
}

/**
 * mock 里落一条装卸货凭证：**同一运单同一类型覆盖、不同类型各自保留**。
 *
 * 与真实接口语义对齐：
 * - 列表（`goodsrecord/query-all`）更新一条记录，`handleType` 不同则新增一条；
 * - 记录详情（`goodsrecord/query-one`）写入三组图片字符串。
 *
 * @param input 提交内容
 * @returns 落库后的记录（列表口径），运单不存在时返回 undefined
 */
export function upsertMockVoucher(input: MockVoucherUpsert): GoodsHandleRecordDTO | undefined {
  const detail = ensureMockWaybillDetail(input.waybillId)
  if (!detail)
    return undefined

  const records = detail.goodsHandleRecordList ?? (detail.goodsHandleRecordList = [])
  const index = records.findIndex(item => item.handleType === input.handleType)
  const previous = index >= 0 ? records[index] : undefined

  // 编辑时优先沿用传入的记录 ID；新增时按类型生成稳定 ID（同类型覆盖不会换 ID）
  const waybillPathId = input.waybillPathId || previous?.waybillPathId || `p${input.handleType}`
  const waybillVoucherId = input.waybillVoucherId || previous?.waybillVoucherId || `v${input.handleType}`

  const next: GoodsHandleRecordDTO = {
    waybillId: detail.waybillId,
    waybillVoucherId,
    waybillPathId,
    handleType: input.handleType,
    handleTime: input.createTime,
    // 批注：编辑时清空磅重要真的清掉；沿用旧值会让「删了磅重还是老数」
    poundListQuantity: input.poundListQuantity != null
      ? input.poundListQuantity.toFixed(2)
      : undefined,
    voucherNumber: input.attachmentUrls.length,
    sceneNumber: input.sceneUrls.length,
    poundListNumber: input.poundUrls.length,
  }

  if (index >= 0)
    records.splice(index, 1, next)
  else
    records.push(next)

  MOCK_HANDLE_RECORD_DETAILS[`${String(input.waybillId)}:${waybillPathId}`] = {
    ...next,
    voucherAttachment: input.attachmentUrls.join(','),
    sceneAttachment: input.sceneUrls.join(','),
    poundListAttachment: input.poundUrls.join(','),
  }

  // 批注：写盘，F5 之后记录还在（图片在 mock 上传时已转 data URL）
  persistMockState()

  return next
}

/* ==========================================================================
 * 审批列表（GET /flow/list、GET /flow/all → WaitFlowDTO[]）
 * ========================================================================== */

/** 后端字段整段 snake_case（评审 P1 已要求改驼峰，改名前前端如实按 snake_case 映射） */
export const MOCK_WAIT_FLOWS: WaitFlowDTO[] = [
  {
    initiator_id: 101,
    actual_name: '习杜',
    flow_name: '运单调度审核',
    waybill_number: 'TYD202610220005',
    short_name: '易运科技',
    driver_name: '张翠山',
    vehicle_number: '川GS1021',
    current_task_name: '智运',
    create_time: '2026-10-22 11:45:59',
  },
  {
    initiator_id: 101,
    actual_name: '习杜',
    flow_name: '付款审核',
    waybill_number: 'TYD202610260009',
    short_name: '易运科技',
    driver_name: '成昆',
    vehicle_number: '川GS1022',
    current_task_name: '蔡武,智运',
    create_time: '2026-10-26 21:50:31',
  },
  {
    initiator_id: 101,
    actual_name: '习杜',
    flow_name: '油卡充值审核',
    waybill_number: 'TYD202610220007',
    short_name: '易运科技',
    driver_name: '张无忌',
    vehicle_number: '川GS1021',
    current_task_name: '蔡武,智运',
    create_time: '2026-10-26 21:50:47',
  },
  {
    initiator_id: 102,
    actual_name: '小红',
    flow_name: '收款审核',
    waybill_number: '',
    short_name: '速运科技',
    driver_name: '',
    vehicle_number: '',
    current_task_name: '智运',
    create_time: '2026-10-25 10:05:12',
  },
  {
    initiator_id: 103,
    actual_name: '欧阳',
    flow_name: '运单调度审核',
    waybill_number: 'TYD202610210004',
    short_name: '速运科技',
    driver_name: '成昆',
    vehicle_number: '川GS1022',
    current_task_name: '调度主管·吴',
    create_time: '2026-10-21 09:20:11',
  },
  {
    initiator_id: 104,
    actual_name: '财务·李',
    flow_name: '付款审核',
    waybill_number: 'TYD202610100008',
    short_name: '华铁供应链',
    driver_name: '张无忌',
    vehicle_number: '川GS1018',
    current_task_name: '财务王',
    create_time: '2026-10-10 16:12:30',
  },
]

/* ==========================================================================
 * 数据选择 / 费用项 / 油卡
 * ========================================================================== */

/** 在途费用类目（GET /cost/query-categories → CostCategoryDTO[]） */
export const MOCK_COST_CATEGORIES: CostCategoryDTO[] = [
  { categoryId: '1', costType: COST_TYPE.CASH, categoryName: '修车费', payMode: PAY_MODE.CASH, sort: 1 },
  { categoryId: '2', costType: COST_TYPE.CASH, categoryName: '购买车辆所需用品', payMode: PAY_MODE.CASH, sort: 2 },
  { categoryId: '3', costType: COST_TYPE.CASH, categoryName: '停车费', payMode: PAY_MODE.CASH, sort: 3 },
  { categoryId: '4', costType: COST_TYPE.CASH, categoryName: '住宿费', payMode: PAY_MODE.CASH, sort: 4 },
  { categoryId: '5', costType: COST_TYPE.CASH, categoryName: '磅费及代付费用', payMode: PAY_MODE.CASH, sort: 5 },
  { categoryId: '6', costType: COST_TYPE.CASH, categoryName: '打印费', payMode: PAY_MODE.CASH, sort: 6 },
  { categoryId: '7', costType: COST_TYPE.CASH, categoryName: '处理违章', payMode: PAY_MODE.CASH, sort: 7 },
  { categoryId: '8', costType: COST_TYPE.CASH, categoryName: '其他', payMode: PAY_MODE.CASH, sort: 8 },
  { categoryId: '21', costType: COST_TYPE.OIL, categoryName: '油卡加油', payMode: PAY_MODE.OIL_CARD, sort: 1 },
  { categoryId: '22', costType: COST_TYPE.OIL, categoryName: '现金加油', payMode: PAY_MODE.CASH, sort: 2 },
  { categoryId: '31', costType: COST_TYPE.ETC, categoryName: 'ETC支付', payMode: PAY_MODE.ETC_CARD, sort: 1 },
  { categoryId: '32', costType: COST_TYPE.ETC, categoryName: '现金支付', payMode: PAY_MODE.CASH, sort: 2 },
  { categoryId: '41', costType: COST_TYPE.UREA, categoryName: '现金支付', payMode: PAY_MODE.CASH, sort: 1 },
  { categoryId: '42', costType: COST_TYPE.UREA, categoryName: '油卡支付', payMode: PAY_MODE.OIL_CARD, sort: 2 },
]

/** 司机油卡（GET /oil/query-card-names → OilCardDTO[]）：后端没有 vehicleId 过滤 */
export const MOCK_OIL_CARDS: OilCardDTO[] = [
  {
    oilCardId: 'oc1',
    oilCardNo: '27831928293101',
    brand: '中石化',
    displayName: '专卡',
    type: 1,
    fuelType: 1,
    balance: 8642.5,
    driverId: '1',
  },
  {
    oilCardId: 'oc2',
    oilCardNo: '27831928293102',
    brand: '中石油',
    displayName: '专卡',
    type: 1,
    fuelType: 2,
    balance: 1580,
    driverId: '1',
  },
  {
    oilCardId: 'oc3',
    oilCardNo: '6601023800188751',
    brand: '中石化',
    displayName: '副卡',
    type: 2,
    fuelType: 1,
    balance: 320,
    driverId: '2',
  },
]

/** 车辆名称列表（GET /data-selection/vehicle-name-list → DataSelectionNameDTO[]） */
export const MOCK_VEHICLE_NAMES: DataSelectionNameDTO[] = [
  { id: 'v1', name: '川GS1021' },
  { id: 'v2', name: '川GS1022' },
  { id: 'v3', name: '川GS1020' },
  { id: 'v4', name: '川GS1019' },
  { id: 'v5', name: '豫R·1234S' },
  { id: 'v6', name: '川GS1018' },
]

/** 审批状态兜底（后端无状态字段，mock 里列表都按待审核展示） */
export const MOCK_FLOW_AUDIT_STATUS = FLOW_AUDIT_STATUS.WAIT

/**
 * 模块加载时合并上次落盘的改动（F5 之后数据还在）。
 *
 * 批注：放在文件末尾调用，保证 MOCK_WAYBILL_LIST / MOCK_WAYBILL_DETAILS /
 * MOCK_HANDLE_RECORD_DETAILS 都已经初始化完。
 */
restoreMockState()
