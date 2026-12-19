package com.zeroone.star.j9.transport.contract.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.time.LocalDateTime;

@Getter
@Setter
@TableName("t_contract_template")
public class ContractTemplateDO {
    /** 合同模板ID */
    @TableId(value = "template_id", type = IdType.ASSIGN_ID)
    private Long templateId;

    /** 合同模板名称 */
    private String templateName;

    /** 合同模板内容 */
    private String templateContent;

    /** 禁用状态：0启用、1禁用 */
    private Integer disableFlag;

    /** 创建时间 */
    private LocalDateTime createTime;

    /** 更新时间 */
    private LocalDateTime updateTime;
}
