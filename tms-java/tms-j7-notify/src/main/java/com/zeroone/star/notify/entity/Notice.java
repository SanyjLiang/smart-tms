package com.zeroone.star.notify.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：OA-通知公告表 DO，对应数据表 t_notice
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_notice")
public class Notice implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 通知公告id
     */
    @TableId(value = "notice_id", type = IdType.INPUT)
    private Long noticeId;

    /**
     * 类型1公告 2动态
     */
    private Long noticeTypeId;

    /**
     * 推送类型 1平台推送 2司机推送
     */
    private Integer noticePushType;

    /**
     * 企业id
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
     * 附件
     */
    private String attachment;

    /**
     * 页面浏览量，传说中的pv
     */
    private Integer pageViewCount;

    /**
     * 用户浏览量，传说中的uv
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
     * 文号，如：1024创新实验室发〔2022〕字第36号
     */
    private String documentNumber;

    /**
     * 是否删除
     */
    private Boolean deletedFlag;

    /**
     * 创建人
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
