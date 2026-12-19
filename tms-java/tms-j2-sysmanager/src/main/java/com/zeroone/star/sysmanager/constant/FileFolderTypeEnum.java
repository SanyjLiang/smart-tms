package com.zeroone.star.sysmanager.constant;

/**
 * 文件目录类型的常量
 * 用于上传、调整目录等场景校验目录类型，避免业务代码直接写数字
 */
public enum FileFolderTypeEnum {
    /**
     * 通用
     */
    COMMON(1, "通用"),
    /**
     * 货主相关
     */
    SHIPPER(2, "货主相关"),
    /**
     * 司机
     */
    DRIVER(3, "司机"),
    /**
     * 车辆
     */
    VEHICLE(4, "车辆"),
    /**
     * 挂车
     */
    BRACKET(5, "挂车"),
    /**
     * 车队
     */
    FLEET(6, "车队"),
    /**
     * 合同
     */
    CONTRACT(7, "合同"),
    /**
     * 通知/公告
     */
    NOTICE(8, "通知/公告"),
    /**
     * 运单凭证
     */
    WAYBILL_VOUCHER(9, "运单凭证"),
    /**
     * 付款单
     */
    PAY_ORDER(10, "付款单"),
    /**
     * 收款单
     */
    RECEIVE_ORDER(11, "收款单"),
    /**
     * 帮助中心
     */
    HELP_DOC(12, "帮助中心"),
    /**
     * 意见反馈
     */
    FEEDBACK(13, "意见反馈"),
    /**
     * 保险
     */
    INSURANCE(14, "保险"),
    /**
     * 车辆费用
     */
    VEHICLE_COST(15, "车辆费用"),
    /**
     * 订单
     */
    ORDER(16, "订单"),
    /**
     * 固定资产
     */
    FIXED_ASSET(17, "固定资产"),
    /**
     * 低值易耗品
     */
    CONSUMABLES(18, "低值易耗品"),
    /**
     * 移动APP
     */
    MOBILE_APP(19, "移动APP"),
    /**
     * 自有车
     */
    CAR_COST(20, "自有车");

    /**
     * 类型编号
     * 用Integer防止空值
     */
    private final Integer value;

    /**
     * 类型描述
     */
    private final String description;

    /**
     * 构造函数
     * @param value 类型编号
     * @param description 类型描述
     */
    private FileFolderTypeEnum(Integer value, String description) {
        this.value = value;
        this.description = description;
    }

    public Integer getValue() {
        return value;
    }

    public String getDescription() {
        return description;
    }

    /**
     * 根据类型编号获取枚举
     *
     * @param value 类型编号
     * @return 匹配上的枚举，未匹配返回 null
     */
    public static FileFolderTypeEnum getByValue(Integer value) {
        if (value == null) {
            return null;
        }
        for (FileFolderTypeEnum type : values()) {
            if (type.value.equals(value)) {
                return type;
            }
        }
        return null;
    }
}
