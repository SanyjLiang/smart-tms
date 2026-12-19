package com.zeroone.star.bizoffice.entity.pic;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.io.Serial;
import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：APP轮播图片（图片管理）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 年年年年
 * @version 1.0.0
 */
@Getter
@Setter
@TableName("t_pic")
public class PicDO implements Serializable {

    @Serial
    private static final long serialVersionUID = 1L;

    /**
     * 主键id
     */
    @TableId(value = "pic_id", type = IdType.ASSIGN_ID)
    private Long picId;

    /**
     * 投放类型
     */
    private Integer type;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 图片标题
     */
    private String title;

    /**
     * 备注
     */
    private String remark;

    /**
     * 图片链接key
     */
    private String imgKey;

    /**
     * 是否启用
     */
    private Byte enableFlag;

    /**
     * 排序
     */
    private Integer seq;

    /**
     * 开始有效时间
     */
    private LocalDateTime startTime;

    /**
     * 结束有效时间
     */
    private LocalDateTime endTime;

    /**
     * 修改时间
     */
    private LocalDateTime updateTime;

    /**
     * 添加时间
     */
    private LocalDateTime createTime;

    /**
     * 创建人id
     */
    private Long createUserId;

    /**
     * 创建人
     */
    private String createUserName;
}
