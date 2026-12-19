package com.zeroone.star.j9.transport.certificate.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.certificate.CertificateReminderSettingDTO;
import com.zeroone.star.project.query.j9.certificate.CertificatePageQuery;
import com.zeroone.star.project.vo.j9.certificate.CertificateListVO;
import com.zeroone.star.project.vo.j9.certificate.CertificateReminderSettingVO;

/**
 * 到期证件业务逻辑层（Service）。
 * 业务板块：运输业务 / 到期证件
 *
 * <p>方法命名按组内编码规范：查询用 query 开头、修改用 modify 开头。</p>
 *
 * @author fengyishi
 */
public interface CertificateService {

    /**
     * 分页查询到期证件列表。
     *
     * <p>查询条件全部可选，任意组合；结果按企业做数据隔离，
     * 只会返回当前登录企业自己的数据。</p>
     *
     * @param query 查询条件（关键字、到期时间范围、所属模块、证件类型、到期状态、分页参数）
     * @return 分页结果，空结果时 rows 为 null（沿用框架 PageDTO 的既有行为）
     */
    PageDTO<CertificateListVO> queryCertificatePage(CertificatePageQuery query);

    /**
     * 查询当前企业的到期提醒时间设置。
     *
     * <p>返回结构固定为 {@code {"typeList":[{"type":1,"days":3}, ...]}}；
     * 企业从未配置过时返回业务默认值（11 个证件类型各提前 3 天）。</p>
     *
     * @return 提醒设置，typeList 一定不为 null
     */
    CertificateReminderSettingVO queryReminderTime();

    /**
     * 批量保存当前企业的到期提醒时间设置。
     *
     * <p>整串设置以 JSON 形式覆盖写入 t_expire_reminder_time.config：
     * 该企业已有记录则更新，没有则新增一条。</p>
     *
     * <p>入参合法性（非空、最多 11 项、type 1~11、days ≥ 0）已由 Controller 的
     * {@code @Valid} 配合 DTO 上的注解拦掉，这里不再重复校验。</p>
     *
     * @param setting 各证件类型的提醒天数设置
     * @return 保存成功返回 true
     */
    boolean modifyReminderTime(CertificateReminderSettingDTO setting);
}
