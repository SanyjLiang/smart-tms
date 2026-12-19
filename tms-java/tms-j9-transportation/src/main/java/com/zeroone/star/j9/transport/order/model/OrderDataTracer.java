package com.zeroone.star.j9.transport.order.model;

import java.time.LocalDateTime;
import lombok.Data;

/**
 * <p>描述：单据操作记录（t_data_tracer）</p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j9
 * @version 1.0.0
 */
@Data
public class OrderDataTracer {

    /** 主键ID。 */
    private Long dataTracerId;

    /** 单据ID。 */
    private Long businessId;

    /** 单据类型。 */
    private Integer businessType;

    /** 单据类型描述。 */
    private String businessTypeDesc;

    /** 操作类型。 */
    private Integer operateType;

    /** 操作类型描述。 */
    private String operateTypeDesc;

    /** 操作内容。 */
    private String operateContent;

    /** 操作人ID。 */
    private Long operatorId;

    /** 操作人名称。 */
    private String operatorName;

    /** 操作人类型。 */
    private Integer operatorType;

    /** 操作人类型描述。 */
    private String operatorTypeDesc;

    /** 请求IP。 */
    private String ip;

    /** User-Agent。 */
    private String userAgent;

    /** 创建时间。 */
    private LocalDateTime createTime;
}
