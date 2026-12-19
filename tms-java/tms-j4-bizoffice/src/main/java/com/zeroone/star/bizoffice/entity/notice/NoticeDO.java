package com.zeroone.star.bizoffice.entity.notice;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.io.Serial;
import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：OA 通知公告实体（对应表 t_notice）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author akbycnt
 * @version 1.0.0
 */
@Getter
@Setter
@TableName("t_notice")
public class NoticeDO implements Serializable {

    @Serial
    private static final long serialVersionUID = 1L;

    /**
     * 通知公告ID（表内无自增，使用雪花算法生成）
     */
    @TableId(value = "notice_id", type = IdType.ASSIGN_ID)
    private Long noticeId;

    /**
     * 通知类型Id（字典见 t_notice_type）
     */
    private Long noticeTypeId;

    /**
     * 推送类型 1平台推送 2司机推送
     */
    private Integer noticePushType;

    /**
     * 企业Id
     */
    private Long enterpriseId;

    /**
     * 标题
     */
    private String title;

    /**
     * 是否全部可见
     */
    private Boolean allVisibleFlag;

    /**
     * 是否定时发布
     */
    private Boolean scheduledPublishFlag;

    /**
     * 发布时间
     */
    private LocalDateTime publishTime;

    /**
     * 文本内容
     */
    private String contentText;

    /**
     * html内容
     */
    private String contentHtml;

    /**
     * 附件，多个以英文逗号分隔
     */
    private String attachment;

    /**
     * 页面浏览量（pv）
     */
    private Integer pageViewCount;

    /**
     * 用户浏览量（uv）
     */
    private Integer userViewCount;

    /**
     * 来源
     */
    private String source;

    /**
     * 作者
     */
    private String author;

    /**
     * 文号
     */
    private String documentNumber;

    /**
     * 逻辑删除标记：0未删除 1已删除
     */
    @TableLogic
    private Boolean deletedFlag;

    /**
     * 创建人Id
     */
    private Long createUserId;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;
}
