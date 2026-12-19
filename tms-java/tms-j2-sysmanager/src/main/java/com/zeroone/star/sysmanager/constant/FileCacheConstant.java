package com.zeroone.star.sysmanager.constant;

/**
 * 文件缓存常量
 */
public interface FileCacheConstant {
    /**
     * 文件元数据缓存键
     */
    String FILE_META_KEY = "sysmanager:file:meta:";

    /**
     * 文件URL缓存键
     */
    String FILE_URL_KEY = "sysmanager:file:url:";

    /**
     * 文件元数据缓存时间，单位分钟
     */
    long FILE_META_TTL_MINUTES = 30L;

    /**
     * 文件URL缓存时间，单位分钟
     */
    long FILE_URL_TTL_MINUTES = 10L;
}
