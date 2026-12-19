package com.zeroone.star.project.vo.j5.shipper.mzj;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;

/**
 * <p>
 * 描述：货主跟进记录详情
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */

@Data
public class ShipperTrackVO {

    @Schema(description = "跟进记录id", example = "1")
    private Long trackId;

    @Schema(description = "货主id", example = "10")
    private Long shipperId;

    @Schema(description = "跟进方式: 1微信 2电话 3面谈", example = "2")
    private Integer trackWay;

    @Schema(description = "被拜访人名称", example = "王伟")
    private String intervieweeName;

    @Schema(description = "跟进内容", example = "电话沟通本月发货计划, 客户预计下周三有一批零担货")
    private String trackContent;

    @Schema(description = "跟进人id", example = "13")
    private Long employeeId;

    @Schema(description = "跟进人名称, 来自 t_employee.actual_name", example = "科夫")
    private String employeeName;

    @Schema(description = "跟进人部门, 来自 t_department.name", example = "销售部")
    private String departmentName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "跟进时间", example = "2026-11-21 10:00:00")
    private Date trackTime;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "下次跟进时间", example = "2026-11-28 10:00:00")
    private Date nextTrackTime;

    @Schema(description = "附件", example = "group1/M00/00/00/xxx.pdf")
    private String attachment;

    @Schema(description = "备注", example = "客户对账期比较敏感")
    private String remark;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "创建时间", example = "2026-11-21 10:00:00")
    private Date createTime;

}
