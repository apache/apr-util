/* Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.
 * The ASF licenses this file to You under the Apache License, Version 2.0
 * (the "License"); you may not use this file except in compliance with
 * the License.  You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/* A compile-only check that the public headers, and the macros applications
 * use from them, work from C++.  Run by the Linux CI workflow, or by hand
 * after configure, with APR's installed headers, e.g.:
 *   g++ -std=c++98 -Wall -Wextra -Wshadow -pedantic -Werror -fsyntax-only \
 *       -Iinclude -I<APR prefix>/include/apr-1 test/testcxx.cpp
 */

#include "apu.h"
#include "apu_errno.h"
#include "apu_version.h"
#include "apr_anylock.h"
#include "apr_base64.h"
#include "apr_buckets.h"
#include "apr_buffer.h"
#include "apr_crypto.h"
#include "apr_date.h"
#include "apr_dbd.h"
#include "apr_dbm.h"
#include "apr_hooks.h"
#include "apr_jose.h"
#include "apr_json.h"
#include "apr_ldap.h"
#include "apr_md4.h"
#include "apr_md5.h"
#include "apr_memcache.h"
#include "apr_optional.h"
#include "apr_optional_hooks.h"
#include "apr_queue.h"
#include "apr_redis.h"
#include "apr_reslist.h"
#include "apr_rmm.h"
#include "apr_sdbm.h"
#include "apr_sha1.h"
#include "apr_siphash.h"
#include "apr_strmatch.h"
#include "apr_thread_pool.h"
#include "apr_uri.h"
#include "apr_uuid.h"
#include "apr_xlate.h"
#include "apr_xml.h"

int testcxx_uses(apr_bucket_brigade *bb, apr_jose_encryption_t *encryption,
                 apr_jose_signature_t *signature);
int testcxx_uses(apr_bucket_brigade *bb, apr_jose_encryption_t *encryption,
                 apr_jose_signature_t *signature)
{
    int n = 0;

    if (!APR_BRIGADE_EMPTY(bb)) {
        apr_bucket *b = APR_BRIGADE_FIRST(bb);
        if (APR_BUCKET_IS_EOS(b)) {
            n++;
        }
    }

    /* Members named after C++ keywords would not compile */
    if (encryption->protected_json || signature->protected_json) {
        n++;
    }

    return n;
}
