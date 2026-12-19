package com.zeroone.star.j9.transport.order.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import java.io.Serial;
import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;
import lombok.Data;

/**
 * 订单地点数据对象，与数据库表t_order_path一一对应。
 *
 * <p>订单ID在现有表中为varchar(100)，因此使用String；接口中的Long订单ID
 * 应由业务层转换。经纬度采用字段名语义，原建表脚本中的两列中文注释写反。
 * 创建时间及更新时间在未显式赋值时由数据库维护。</p>
 *
 * @author Aixchen
 * @version 1.0.0
 */
@Data
@TableName("t_order_path")
public class OrderPathDO implements Serializable {

    @Serial
    private static final long serialVersionUID = 1L;

    /** 订单地点主键ID，非数据库自增，由MyBatis-Plus分配。 */
    @TableId(value = "order_path_id", type = IdType.ASSIGN_ID)
    private Long orderPathId;

    /** 所属订单ID，对应varchar(100)，不使用Long映射。 */
    @TableField("order_id")
    private String orderId;

    /** 地点类型：1-提箱，2-装货，3-卸货，4-还箱。 */
    @TableField("type")
    private Integer type;

    /** 省份编码，最长100个字符。 */
    @TableField("province")
    private String province;

    /** 省份名称，最长100个字符。 */
    @TableField("province_name")
    private String provinceName;

    /** 城市编码，最长100个字符。 */
    @TableField("city")
    private String city;

    /** 城市名称，最长100个字符。 */
    @TableField("city_name")
    private String cityName;

    /** 区县编码，最长100个字符，可为空。 */
    @TableField("district")
    private String district;

    /** 区县名称，最长100个字符，可为空。 */
    @TableField("district_name")
    private String districtName;

    /** 详细地址，最长255个字符，可为空。 */
    @TableField("address")
    private String address;

    /** 联系人姓名，最长100个字符，可为空。 */
    @TableField("contact_name")
    private String contactName;

    /** 联系电话，最长100个字符，可为空。 */
    @TableField("contact_phone")
    private String contactPhone;

    /** 经度，对应decimal(20,6)，可为空。 */
    @TableField("longitude")
    private BigDecimal longitude;

    /** 纬度，对应decimal(20,6)，可为空。 */
    @TableField("latitude")
    private BigDecimal latitude;

    /** 更新时间，数据库默认当前时间，更新记录时自动刷新。 */
    @TableField("update_time")
    private LocalDateTime updateTime;

    /** 创建时间，数据库默认当前时间。 */
    @TableField("create_time")
    private LocalDateTime createTime;
}
