package com.zeroone.star.j9.transport.certificate;

import com.zeroone.star.j9.transport.certificate.entity.ExpiredCertificateDO;
import com.zeroone.star.project.dto.j9.certificate.CertificateReminderTimeDTO;
import com.zeroone.star.project.vo.j9.certificate.CertificateListVO;
import com.zeroone.star.project.vo.j9.certificate.CertificateReminderSettingVO;
import com.zeroone.star.project.vo.j9.certificate.CertificateReminderTimeVO;

import java.util.ArrayList;
import java.util.List;

/**
 * 到期证件模块的领域模型转换器（DO ↔ VO/DTO）。
 * 业务板块：运输业务 / 到期证件
 *
 * <p>为什么单独写一个类：</p>
 * <ul>
 *   <li>各层之间的模型转换集中在一个地方，Service 里只关心业务逻辑，不掺字段搬运；</li>
 *   <li>手工逐字段赋值，不用反射拷贝。好处是字段增删时编译期就会报错，
 *       不会出现"改完 DO 忘了改 VO、运行时才发现少字段"这种隐形问题。</li>
 * </ul>
 *
 * @author fengyishi
 */
public final class CertificateConverter {

    /** 证件类型最小值（1-身份证） */
    public static final int TYPE_MIN = 1;

    /** 证件类型最大值（11-挂靠企业道运证） */
    public static final int TYPE_MAX = 11;

    /**
     * 未配置过提醒时间时使用的默认提前提醒天数。
     * 取自项目初始化脚本 documents/02、项目需求/数据库/zo_tms_init_enterprise.sql，
     * 里面企业1的初始配置就是 11 个证件类型各提前 3 天。
     */
    public static final int DEFAULT_REMINDER_DAYS = 3;

    /** 工具类不允许实例化 */
    private CertificateConverter() {
    }

    /**
     * 到期证件 DO → 列表项 VO。
     *
     * <p>DO 里的 enterpriseId 属于数据隔离字段，不给前端，所以不往 VO 上搬。</p>
     *
     * @param src 数据库查出来的到期证件
     * @return 返回给前端的列表项；入参为 null 时返回 null
     */
    public static CertificateListVO toListVO(ExpiredCertificateDO src) {
        if (src == null) {
            return null;
        }
        CertificateListVO vo = new CertificateListVO();
        vo.setId(src.getId());
        vo.setModuleType(src.getModuleType());
        vo.setModuleId(src.getModuleId());
        vo.setModuleName(src.getModuleName());
        vo.setType(src.getType());
        vo.setStatus(src.getStatus());
        vo.setExpiredTime(src.getExpiredTime());
        vo.setRemark(src.getRemark());
        vo.setCreateTime(src.getCreateTime());
        vo.setUpdateTime(src.getUpdateTime());
        return vo;
    }

    /**
     * 单项提醒设置 DTO → 单项提醒时间 VO。
     *
     * @param src 请求体里的单项设置
     * @return 用于序列化存档、或回给前端的单项；入参为 null 时返回 null
     */
    public static CertificateReminderTimeVO toReminderTimeVO(CertificateReminderTimeDTO src) {
        if (src == null) {
            return null;
        }
        CertificateReminderTimeVO vo = new CertificateReminderTimeVO();
        vo.setType(src.getType());
        vo.setDays(src.getDays());
        return vo;
    }

    /**
     * 一批单项设置 DTO → 带 typeList 外层结构的 VO。
     *
     * <p>这个方法同时用于两个地方：</p>
     * <ol>
     *   <li>保存时把请求体转成 {@code {"typeList":[...]}} 这串 JSON 存进 config 字段；</li>
     *   <li>查询时如果没有历史配置，用它拼默认配置。</li>
     * </ol>
     *
     * @param srcList 单项设置列表，允许为 null
     * @return 外层包好 typeList 的 VO，typeList 一定不为 null
     */
    public static CertificateReminderSettingVO toSettingVO(List<CertificateReminderTimeDTO> srcList) {
        List<CertificateReminderTimeVO> typeList = new ArrayList<>();
        if (srcList != null) {
            for (CertificateReminderTimeDTO src : srcList) {
                CertificateReminderTimeVO item = toReminderTimeVO(src);
                if (item != null) {
                    typeList.add(item);
                }
            }
        }
        CertificateReminderSettingVO vo = new CertificateReminderSettingVO();
        vo.setTypeList(typeList);
        return vo;
    }

    /**
     * 构造默认提醒配置：11 个证件类型，每个都提前 {@link #DEFAULT_REMINDER_DAYS} 天。
     *
     * <p>用于「企业从来没保存过提醒设置」的情况——此时数据库里查不到记录，
     * 直接返回业务默认值比返回空列表更友好，也不会让前端设置页一片空白。</p>
     *
     * @return 默认的提醒设置（typeList 含 11 项）
     */
    public static CertificateReminderSettingVO buildDefaultSetting() {
        List<CertificateReminderTimeVO> typeList = new ArrayList<>(TYPE_MAX - TYPE_MIN + 1);
        for (int type = TYPE_MIN; type <= TYPE_MAX; type++) {
            CertificateReminderTimeVO item = new CertificateReminderTimeVO();
            item.setType(type);
            item.setDays(DEFAULT_REMINDER_DAYS);
            typeList.add(item);
        }
        CertificateReminderSettingVO vo = new CertificateReminderSettingVO();
        vo.setTypeList(typeList);
        return vo;
    }
}
